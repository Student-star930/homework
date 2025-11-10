#include"Client.h"
#pragma comment(lib,"ws2_32.lib")
#include<iostream>

int main()
{


	Client client;
	if (!client.Init("127.0.0.1", 2345))
	{
		std::cout << "dhbejn" << std::endl;
	}
	else
		std::cout << "connect success " << std::endl;
	
	client.start();
	system("pause");
	return 0;
}