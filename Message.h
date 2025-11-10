#pragma once
#include<cstring>
enum class CMD
{
	LOGIN,
	LOGOUT,
	LOGIN_RESULT,
	LOGOUT_RESULT,
	NO_CMD

};
struct  Header
{
	CMD cmd;
	unsigned dataLength;
	Header() :cmd(CMD::NO_CMD), dataLength(0) {}
	Header(CMD cmd_, unsigned dataLength_) : cmd(cmd_), dataLength(dataLength_) {}

};
struct Login :public Header
{
	char userName[32];
	char passwd[32];
	Login(const char* usrName_, const char* passwd_) :Header(CMD::LOGIN, sizeof(Login))
	{
		strcpy_s(userName, 32, usrName_);
		strcpy_s(passwd, 32, passwd_);
	}
	Login() :Header(CMD::LOGIN, sizeof(Login)), userName{ 0 }, passwd{ 0 } {}
};
struct Logout : public Header
{
	unsigned logoutNum;
	Logout(unsigned logoutNum_) : Header(CMD::LOGOUT, sizeof(Logout)), logoutNum(logoutNum_)
	{
	}
	Logout() :Header(CMD::LOGOUT, sizeof(Logout)), logoutNum(0) {}
};
struct login_result :public Header
{
	unsigned loginResultNum;
	login_result(unsigned loginResultNum_) :Header(CMD::LOGIN_RESULT, sizeof(login_result)), loginResultNum(loginResultNum_)
	{}
	login_result() :Header(CMD::LOGIN_RESULT, sizeof(login_result)), loginResultNum(0) {}
};

struct logout_result :public Header
{
	unsigned logoutResultNum;
	logout_result(unsigned logoutResultNum_) :Header(CMD::LOGOUT_RESULT, sizeof(logout_result)), logoutResultNum(logoutResultNum_)
	{}

};
#pragma once
