#define _WINSOCK_DEPRECATED_NO_WARNINGS
#include <winsock2.h>
#include <ws2tcpip.h>
#include <iostream>
#include <fstream>
#include <vector>
#include <string>

// Winsock 라이브러리 링크 (Visual Studio 기준)
#pragma comment(lib, "ws2_32.lib")

int main() {
    // 1. 설정값 (전송할 파일 경로와 이름 지정)
    const int PORT = 8080;
    const std::string FILE_PATH = "test.txt";       // 실제 서버에 있는 파일 경로
    const std::string DOWNLOAD_NAME = "sample.txt"; // 브라우저에서 다운로드될 이름

    // 2. 전송할 파일 미리 읽어두기 (바이너리 모드)
    std::ifstream file(FILE_PATH, std::ios::binary | std::ios::ate);
    if (!file.is_open()) {
        std::cerr << "파일을 열 수 없습니다: " << FILE_PATH << std::endl;
        return 1;
    }
    std::streamsize fileSize = file.tellg();
    file.seekg(0, std::ios::beg);

    std::vector<char> fileBuffer(fileSize);
    if (!file.read(fileBuffer.data(), fileSize)) {
        std::cerr << "파일 읽기에 실패했습니다." << std::endl;
        return 1;
    }
    file.close();

    // 3. Winsock 초기화
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        std::cerr << "WSAStartup 실패" << std::endl;
        return 1;
    }

    // 4. 소켓 생성 및 바인딩
    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(PORT);

    if (bind(serverSocket, (sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
        std::cerr << "Bind 실패" << std::endl;
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    listen(serverSocket, SOMAXCONN);
    std::cout << "서버 실행 중... 브라우저에서 http://localhost:" << PORT << " 접속" << std::endl;

    // 5. 클라이언트 연결 대기 및 파일 전송 루프
    while (true) {
        SOCKET clientSocket = accept(serverSocket, nullptr, nullptr);
        if (clientSocket == INVALID_SOCKET) continue;

        // 클라이언트 요청 수신 (간단히 버퍼 비우기 용도)
        char recvBuf[1024];
        recv(clientSocket, recvBuf, sizeof(recvBuf), 0);

        // HTTP 응답 헤더 작성
        std::string header =
            "HTTP/1.1 200 OK\r\n"
            "Content-Type: application/octet-stream\r\n"
            "Content-Disposition: attachment; filename=\"" + DOWNLOAD_NAME + "\"\r\n"
            "Content-Length: " + std::to_string(fileSize) + "\r\n"
            "Connection: close\r\n\r\n";

        // 헤더 전송 후 파일 본문(바이너리) 전송
        send(clientSocket, header.c_str(), (int)header.size(), 0);
        send(clientSocket, fileBuffer.data(), (int)fileBuffer.size(), 0);

        std::cout << "파일 전송 완료 (" << fileSize << " bytes)" << std::endl;
        closesocket(clientSocket);
    }

    closesocket(serverSocket);
    WSACleanup();
    return 0;
}