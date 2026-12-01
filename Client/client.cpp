#define _WINSOCK_DEPRECATED_NO_WARNINGS
#include <winsock2.h>
#include <ws2tcpip.h>
#include <iostream>

#pragma comment(lib, "ws2_32.lib")

int main() {

    // 3. Winsock 초기화
    WSADATA wsaData;
    WSAStartup(MAKEWORD(2, 2), &wsaData);

    HOSTENT* host = gethostbyname("yahoo.com");

    printf("공식 이름 : %s\n", host->h_name);

    for (int i = 0; i < host->h_length; ++i)
    {
        struct in_addr* addr = (struct in_addr*)host->h_addr_list[i];
        
        printf("ip : %s\n", inet_ntoa(*addr));
    }


    //// 4. 소켓 생성 및 바인딩
    //SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    //sockaddr_in serverAddr{};
    //serverAddr.sin_family = AF_INET;
    //serverAddr.sin_addr.s_addr = INADDR_ANY;
    //serverAddr.sin_port = htons(PORT);

    //if (bind(serverSocket, (sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
    //    std::cerr << "Bind 실패" << std::endl;
    //    closesocket(serverSocket);
    //    WSACleanup();
    //    return 1;
    //}

    //listen(serverSocket, SOMAXCONN);
    //std::cout << "서버 실행 중... 브라우저에서 http://localhost:" << PORT << " 접속" << std::endl;

    //// 5. 클라이언트 연결 대기 및 파일 전송 루프
    //while (true) {
    //    SOCKET clientSocket = accept(serverSocket, nullptr, nullptr);
    //    if (clientSocket == INVALID_SOCKET) continue;

    //    // 클라이언트 요청 수신 (간단히 버퍼 비우기 용도)
    //    char recvBuf[1024];
    //    recv(clientSocket, recvBuf, sizeof(recvBuf), 0);

    //    std::cout << recvBuf << std::endl;

    //    // HTTP 응답 헤더 작성
    //    std::string header =
    //        "HTTP/1.1 200 OK\r\n"
    //        "Content-Type: text/html\r\n"
    //        "Content-Length: " + std::to_string(fileSize) + "\r\n"
    //        "Connection: close\r\n\r\n";

    //    // 헤더 전송 후 파일 본문(바이너리) 전송
    //    send(clientSocket, header.c_str(), (int)header.size(), 0);
    //    send(clientSocket, fileBuffer.data(), (int)fileBuffer.size(), 0);

    //    std::cout << "파일 전송 완료 (" << fileSize << " bytes)" << std::endl;
    //    closesocket(clientSocket);
    //}

    //closesocket(serverSocket);
    WSACleanup();
    return 0;
}