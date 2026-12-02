@echo off
pushd %~dp0

REM vcpkg protoc.exe ½ÇÇà
C:\vcpkg\installed\x64-windows\tools\protobuf\protoc.exe -I=./ --cpp_out=./ Protocol.proto

IF ERRORLEVEL 1 (
	echo [ERROR] Failded to generate packets!
	pause
)
ELSE (
	echo [Success] Protocol.pb.h and Protocol.pb.cc generated!
)

popd