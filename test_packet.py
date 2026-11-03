import socket
import struct
import time

SERVER_IP = '127.0.0.1'
SERVER_PORT = 7777

def test_single_client():
    print(f"[*] Connecting to {SERVER_IP}:{SERVER_PORT}...")
    try:
        s = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        s.connect((SERVER_IP, SERVER_PORT))
        print("[+] Connected successfully!")

        messages = [
            "Hello, Server!",
            "Echo test packet #1",
            "Echo test packet #2",
            "IOCP Network Core is Working!",
            "Bye Server!"
        ]

        for i, msg in enumerate(messages, 1):
            payload = msg.encode('utf-8')
            
            # [헤더 조립] size(2바이트) + id(2바이트)
            # size는 헤더(4바이트) + 페이로드 크기
            packet_size = 4 + len(payload)
            packet_id = 1  # 1번 패킷
            header = struct.pack('<HH', packet_size, packet_id)
            packet = header + payload

            print(f"\n[Client Send #{i}] (ID:{packet_id}, Size:{packet_size}) : {msg}")
            s.sendall(packet)

            # 서버로부터 에코 수신
            recv_data = s.recv(1024)
            if len(recv_data) >= 4:
                # 받은 데이터에서 헤더와 문자열 분리
                r_size, r_id = struct.unpack('<HH', recv_data[:4])
                r_msg = recv_data[4:].decode('utf-8', errors='ignore')
                print(f"[Client Recv #{i}] (ID:{r_id}, Size:{r_size}) : {r_msg}")

            time.sleep(0.5)

        print("\n[*] Closing connection...")
        s.close()
        print("[+] Test Completed Successfully!")

    except Exception as e:
        print(f"[-] Connection Error: {e}")

if __name__ == '__main__':
    test_single_client()