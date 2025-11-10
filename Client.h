#pragma once
#include<WinSock2.h>
#include"Message.h"
const unsigned RECV_BUF_SIZE = 1024;
class Client
{
public:
	Client();
	~Client();
	void close();
	bool Init(const char* ip, unsigned short port);
	bool  start();
	void recvMsg();
	void conductMsg(Header* pHeader);






private:
	SOCKET servSock;
	//第一缓冲区
	char szBuf[RECV_BUF_SIZE];
	//第二缓冲区
	char szMsgBuf[RECV_BUF_SIZE*10];
	//第二缓冲区数据长度
	unsigned msgBufLength = 0;





};