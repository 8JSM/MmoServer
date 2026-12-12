import socket
import struct
import threading
import sys
import Protocol_pb2

SERVER_IP = '127.0.0.1'
SERVER_PORT = 7777


def recv_exact(sock, length):
    data = bytearray()
    while len(data) < length:
        chunk = sock.recv(length - len(data))
        if not chunk:
            return None
        data.extend(chunk)
    return bytes(data)


def send_packet(sock, pkt_id, pkt):
    payload = pkt.SerializeToString()
    header = struct.pack('<HH', 4 + len(payload), pkt_id)
    sock.sendall(header + payload)


def recv_packet(sock):
    header = recv_exact(sock, 4)
    if not header:
        return None, None
    size, pkt_id = struct.unpack('<HH', header)
    payload = recv_exact(sock, size - 4)
    if payload is None:
        return None, None
    return pkt_id, payload


def recv_loop(sock):
    try:
        while True:
            pkt_id, payload = recv_packet(sock)
            if pkt_id is None:
                print("\n[Disconnected from server]")
                break

            if pkt_id == Protocol_pb2.PKT_S_SPAWN:
                pkt = Protocol_pb2.S_SPAWN()
                pkt.ParseFromString(payload)
                for p in pkt.players:
                    print(f"\n[S_SPAWN] PlayerId={p.playerId}, Name={p.name}, Pos=({p.x}, {p.y}, {p.z})")

            elif pkt_id == Protocol_pb2.PKT_S_DESPAWN:
                pkt = Protocol_pb2.S_DESPAWN()
                pkt.ParseFromString(payload)
                print(f"\n[S_DESPAWN] PlayerIds={list(pkt.playerIds)}")

            elif pkt_id == Protocol_pb2.PKT_S_MOVE:
                pkt = Protocol_pb2.S_MOVE()
                pkt.ParseFromString(payload)
                print(f"\n[S_MOVE] PlayerId={pkt.playerId}, Pos=({pkt.x}, {pkt.y}, {pkt.z}), Yaw={pkt.yaw}")

            else:
                print(f"\n[Recv] Unknown Packet ID: {pkt_id}")
    except OSError:
        pass


def main():
    name = sys.argv[1] if len(sys.argv) > 1 else "TestUser"

    s = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    s.connect((SERVER_IP, SERVER_PORT))
    print(f"[+] Connected to {SERVER_IP}:{SERVER_PORT}")

    # 1. C_LOGIN
    send_packet(s, Protocol_pb2.PKT_C_LOGIN, Protocol_pb2.C_LOGIN(name=name))
    pkt_id, payload = recv_packet(s)
    login_res = Protocol_pb2.S_LOGIN()
    login_res.ParseFromString(payload)
    print(f"[S_LOGIN] Success={login_res.success}, PlayerId={login_res.playerId}")

    # 2. C_ENTER_GAME
    send_packet(s, Protocol_pb2.PKT_C_ENTER_GAME, Protocol_pb2.C_ENTER_GAME(playerId=login_res.playerId))
    pkt_id, payload = recv_packet(s)
    enter_res = Protocol_pb2.S_ENTER_GAME()
    enter_res.ParseFromString(payload)
    print(f"[S_ENTER_GAME] Success={enter_res.success}, Name={enter_res.player.name}")

    # 3. Start background receive thread for S_SPAWN / S_MOVE / S_DESPAWN
    t = threading.Thread(target=recv_loop, args=(s,), daemon=True)
    t.start()

    print("\n--- Commands ---")
    print("  x y z [yaw] : Send C_MOVE (e.g. 100 200 0 90)")
    print("  q           : Quit")

    try:
        while True:
            cmd = input("> ").strip()
            if cmd.lower() == 'q':
                break
            if not cmd:
                continue

            parts = cmd.split()
            try:
                x = float(parts[0])
                y = float(parts[1]) if len(parts) > 1 else 0.0
                z = float(parts[2]) if len(parts) > 2 else 0.0
                yaw = float(parts[3]) if len(parts) > 3 else 0.0
            except ValueError:
                print("Invalid format. Example: 100 200 0 90")
                continue

            move_pkt = Protocol_pb2.C_MOVE(x=x, y=y, z=z, yaw=yaw)
            send_packet(s, Protocol_pb2.PKT_C_MOVE, move_pkt)
    finally:
        s.close()
        print("[*] Connection closed.")


if __name__ == '__main__':
    main()
