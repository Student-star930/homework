#include"Client.h"
#include<WS2tcpip.h>
#include<iostream>
#include<thread>
Client::Client():servSock(INVALID_SOCKET)
{

}
Client::~Client()
{
	close();

}
void Client::close()
{

	if (servSock != INVALID_SOCKET)
	{
		closesocket(servSock);
		WSACleanup();

	}

}



bool Client::Init(const char* ip, unsigned short port)
{
	WSADATA data{};
	if (WSAStartup(MAKEWORD(2, 2), &data) == SOCKET_ERROR)
	{
		std::cout << "WSAStartup is error,error num is" << WSAGetLastError() << std::endl;
		return false;
	}
	servSock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
	if (servSock == INVALID_SOCKET)
	{
		std::cout << "SOCKET func is error ,num is:" << WSAGetLastError() << std::endl;
		WSACleanup();
		return false;
	}
	sockaddr_in servAddr;
	servAddr.sin_family = AF_INET;
	servAddr.sin_port = htons(port);
	inet_pton(AF_INET, ip, &servAddr.sin_addr);

	if (connect(servSock, (sockaddr*)&servAddr, sizeof(sockaddr)) == SOCKET_ERROR)
	{
		std::cout << "CONNECT func is error ,num is:" << WSAGetLastError() << std::endl;
		closesocket(servSock);
		WSACleanup();
		return false;
	}
	return true;
	std::cout << "connect success " << std::endl;



}
bool Client:: start()
{
	std::thread recvThread(&Client::recvMsg, this);
	recvThread.detach();
	while (1)
	{

		Login login("aaaa", "bbbb");
		if (send(servSock, (char*)&login, sizeof(Login), 0) <= 0)
		{
			std::cout << "send func error,error num is" << WSAGetLastError() << std::endl;

			break;
		}
		
		

		
		Sleep(100);

	}
	return true;
}
void Client::recvMsg()
{
	while (1)
	{
		int recvRet = recv(servSock, szBuf, RECV_BUF_SIZE, 0);
		if (recvRet <= 0)
		{
			std::cout << "recv func error num is:" << std::endl;
		}
		//
		memcpy_s(szMsgBuf+msgBufLength, RECV_BUF_SIZE * 10- msgBufLength, szBuf, (unsigned)recvRet);

		msgBufLength += (unsigned)recvRet;
		while (msgBufLength >= sizeof(Header))
		{
			Header* pHeader = (Header*)szMsgBuf;
			if (pHeader->dataLength <= msgBufLength)
			{
				unsigned tmpLength= msgBufLength-pHeader->dataLength;
				conductMsg(pHeader);
				memcpy(szMsgBuf, szMsgBuf + pHeader->dataLength, tmpLength);
					msgBufLength = tmpLength;

			}
			else
			{
				break;
			}
		}


	}
}
void Client::conductMsg(Header* pheader)
{
	switch (pheader->cmd)
	{
	case CMD::LOGIN_RESULT:
		{
			
			login_result *plogin_result = (login_result*)pheader;
			std::cout << plogin_result->loginResultNum << std::endl;
			break;
		}


	}




}