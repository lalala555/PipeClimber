#include "HydfSdk.h"
#include <memory.h>
#include "USRError.h"
#include <arpa/inet.h>
#include <stdio.h>
#include "TcUnsSocket.h"
#include "TcUnsThread.h"

#define HYDF_PACKET_HEAD_LEN	24
#define HYDF_COMMAND_HEAD_LEN	76
#define HYDF_MSG_BUFF_SIZE		10240		

class HydfPacketHead
{
public:
	HydfPacketHead()
	{
		m_cMagic = 0xff;
		m_cVersion = 0x01;
		m_nSeq = 0;
		m_nAck = 0;
		m_cFlag = 0;
		m_nOffset = 0;
		m_sSessionID = 0;
		memset(m_szReserve, 0, 3);
		m_nPayloadLen = 0;
	}

	~HydfPacketHead()
	{
	}

	HydfPacketHead(const HydfPacketHead& p_objHydfPacketHead)
	{
		assign(p_objHydfPacketHead);
	}
	HydfPacketHead& operator=(const HydfPacketHead& p_objHydfPacketHead)
	{
		if (this == &p_objHydfPacketHead)
			return *this;

		assign(p_objHydfPacketHead);
		return *this;
	}
	void assign(const HydfPacketHead& p_objHydfPacketHead)
	{
		m_cMagic = p_objHydfPacketHead.m_cMagic;
		m_cVersion = p_objHydfPacketHead.m_cVersion;
		m_nSeq = p_objHydfPacketHead.m_nSeq;
		m_nAck = p_objHydfPacketHead.m_nAck;
		m_cFlag = p_objHydfPacketHead.m_cFlag;
		m_nOffset = p_objHydfPacketHead.m_nOffset;
		m_sSessionID = p_objHydfPacketHead.m_sSessionID;
		memcpy(m_szReserve, p_objHydfPacketHead.m_szReserve, 3);
		m_nPayloadLen = p_objHydfPacketHead.m_nPayloadLen;
	}

	int getPacketHead(char* p_pszBuff, unsigned int p_nBuffSize, unsigned int& p_nDataLen) const
	{
		if (p_nBuffSize < 24)
			return USR_ERR_SYS_NOT_ENOUGH_MEMORY;

		unsigned int nPos = 0;
		memcpy(p_pszBuff + nPos, (char*)&m_cMagic, sizeof(m_cMagic));
		nPos += sizeof(m_cMagic);

		memcpy(p_pszBuff + nPos, (char*)&m_cVersion, sizeof(m_cVersion));
		nPos += sizeof(m_cVersion);

		unsigned int nSeq = htonl(m_nSeq);
		memcpy(p_pszBuff + nPos, (char*)&nSeq, sizeof(m_nSeq));
		nPos += sizeof(m_nSeq);

		unsigned int nAck = htonl(m_nAck);
		memcpy(p_pszBuff + nPos, (char*)&nAck, sizeof(m_nAck));
		nPos += sizeof(m_nAck);

		memcpy(p_pszBuff + nPos, (char*)&m_cFlag, sizeof(m_cFlag));
		nPos += sizeof(m_cFlag);

		unsigned int nOffset = htonl(m_nOffset);
		memcpy(p_pszBuff + nPos, (char*)&nOffset, sizeof(m_nOffset));
		nPos += sizeof(m_nOffset);

		unsigned short nSessionId = htons(m_sSessionID);
		memcpy(p_pszBuff + nPos, (char*)&nSessionId, sizeof(m_sSessionID));
		nPos += sizeof(m_sSessionID);

		memcpy(p_pszBuff + nPos, m_szReserve, 3);
		nPos += 3;

		unsigned int nPayloadLen = htonl(m_nPayloadLen);
		memcpy(p_pszBuff + nPos, (char*)&nPayloadLen, sizeof(m_nPayloadLen));
		nPos += sizeof(m_nPayloadLen);

		p_nDataLen = nPos;
		return USR_SUCCESS;
	}

	int parsePacketHead(const char* p_pszBuff, unsigned int p_nDataLen, unsigned int& p_nConsumeLen)
	{
		if (p_nDataLen < 24)
			return USR_ERR_SYS_BAD_LENGTH;

		unsigned int nPos = 0;
		memcpy(&m_cMagic, p_pszBuff + nPos, sizeof(m_cMagic));
		nPos += sizeof(m_cMagic);

		memcpy(&m_cVersion, p_pszBuff + nPos, sizeof(m_cVersion));
		nPos += sizeof(m_cVersion);

		memcpy(&m_nSeq, p_pszBuff + nPos, sizeof(m_nSeq));
		nPos += sizeof(m_nSeq);
		m_nSeq = ntohl(m_nSeq);

		memcpy(&m_nAck, p_pszBuff + nPos, sizeof(m_nAck));
		nPos += sizeof(m_nAck);
		m_nAck = ntohl(m_nAck);

		memcpy(&m_cFlag, p_pszBuff + nPos, sizeof(m_cFlag));
		nPos += sizeof(m_cFlag);

		memcpy(&m_nOffset, p_pszBuff + nPos, sizeof(m_nOffset));
		nPos += sizeof(m_nOffset);
		m_nOffset = ntohl(m_nOffset);

		memcpy(&m_sSessionID, p_pszBuff + nPos, sizeof(m_sSessionID));
		nPos += sizeof(m_sSessionID);
		m_sSessionID = ntohs(m_sSessionID);

		memcpy(m_szReserve, p_pszBuff + nPos, 3);
		nPos += 3;

		memcpy(&m_nPayloadLen, p_pszBuff + nPos, sizeof(m_nPayloadLen));
		nPos += sizeof(m_nPayloadLen);
		m_nPayloadLen = ntohl(m_nPayloadLen);

		p_nConsumeLen = nPos;
		return USR_SUCCESS;
	}

//private:
	unsigned char    m_cMagic;
	unsigned char    m_cVersion;
	unsigned int     m_nSeq;
	unsigned int     m_nAck;
	unsigned char    m_cFlag;
	unsigned int     m_nOffset;
	unsigned short   m_sSessionID;
	unsigned char    m_szReserve[3];
	unsigned int     m_nPayloadLen;
};

class HydfCommandHead
{
public:
	HydfCommandHead()
	{
		m_nCommandID = 0;
		m_cCommandVersion = 0x01;
		memset(m_szSourceID, 0, 32);
		memset(m_szDestID, 0, 32);
		memset(m_szReserve, 0, 3);
		m_nPayloadLen = 0;
	}

	~HydfCommandHead()
	{
	}

	HydfCommandHead(const HydfCommandHead& p_objHydfCommandHead)
	{
		assign(p_objHydfCommandHead);
	}
	HydfCommandHead& operator=(const HydfCommandHead& p_objHydfCommandHead)
	{
		if (this == &p_objHydfCommandHead)
			return *this;

		assign(p_objHydfCommandHead);
		return *this;
	}
	void assign(const HydfCommandHead& p_objHydfCommandHead)
	{
		m_nCommandID = p_objHydfCommandHead.m_nCommandID;
		m_cCommandVersion = p_objHydfCommandHead.m_cCommandVersion;
		memcpy(m_szSourceID, p_objHydfCommandHead.m_szSourceID, 32);
		memcpy(m_szDestID, p_objHydfCommandHead.m_szDestID, 32);
		memcpy(m_szReserve, p_objHydfCommandHead.m_szReserve, 3);
		m_nPayloadLen = p_objHydfCommandHead.m_nPayloadLen;
	}

	int getCommandHead(char* p_pszBuff, unsigned int p_nBuffSize, unsigned int& p_nDataLen) const
	{
		if (p_nBuffSize < 76)
			return USR_ERR_SYS_NOT_ENOUGH_MEMORY;

		unsigned int nPos = 0;
		unsigned int nCommandID = htonl(m_nCommandID);
		memcpy(p_pszBuff + nPos, (char*)&nCommandID, sizeof(m_nCommandID));
		nPos += sizeof(m_nCommandID);

		memcpy(p_pszBuff + nPos, (char*)&m_cCommandVersion, sizeof(m_cCommandVersion));
		nPos += sizeof(m_cCommandVersion);

		memcpy(p_pszBuff + nPos, (char*)&m_szSourceID, 32);
		nPos += 32;

		memcpy(p_pszBuff + nPos, (char*)&m_szDestID, 32);
		nPos += 32;

		memcpy(p_pszBuff + nPos, m_szReserve, 3);
		nPos += 3;

		unsigned int nPayloadLen = htonl(m_nPayloadLen);
		memcpy(p_pszBuff + nPos, (char*)&nPayloadLen, sizeof(m_nPayloadLen));
		nPos += sizeof(m_nPayloadLen);

		p_nDataLen = nPos;
		return USR_SUCCESS;
	}

	int parseCommandHead(const char* p_pszBuff, unsigned int p_nDataLen, unsigned int& p_nConsumeLen)
	{
		if (p_nDataLen < 76)
			return USR_ERR_SYS_BAD_LENGTH;

		unsigned int nPos = 0;
		memcpy(&m_nCommandID, p_pszBuff + nPos, sizeof(m_nCommandID));
		nPos += sizeof(m_nCommandID);
		m_nCommandID = ntohl(m_nCommandID);

		memcpy(&m_cCommandVersion, p_pszBuff + nPos, sizeof(m_cCommandVersion));
		nPos += sizeof(m_cCommandVersion);

		memcpy(m_szSourceID, p_pszBuff + nPos, 32);
		nPos += 32;

		memcpy(m_szDestID, p_pszBuff + nPos, 32);
		nPos += 32;

		memcpy(m_szReserve, p_pszBuff + nPos, 3);
		nPos += 3;

		memcpy(&m_nPayloadLen, p_pszBuff + nPos, sizeof(m_nPayloadLen));
		nPos += sizeof(m_nPayloadLen);
		m_nPayloadLen = ntohl(m_nPayloadLen);

		p_nConsumeLen = nPos;
		return USR_SUCCESS;
	}

	//private:
	unsigned int     m_nCommandID;
	unsigned char    m_cCommandVersion;
	unsigned char    m_szSourceID[32];
	unsigned char    m_szDestID[32];
	unsigned char    m_szReserve[3];
	unsigned int     m_nPayloadLen;
};

class HydfResponseCommand
{
public:
	HydfResponseCommand()
	{
		m_nRequestCommandID = 0;
		m_nSuccessdFlag = 0;
		m_nErrorNo = 0;

		int nPayloadLen = sizeof(m_nRequestCommandID) + sizeof(m_nSuccessdFlag) + sizeof(m_nErrorNo);
		m_objCommandHead.m_nCommandID = 5;
		m_objCommandHead.m_nPayloadLen = nPayloadLen;

		nPayloadLen += sizeof(m_objCommandHead);
		m_objPacketHead.m_nPayloadLen = nPayloadLen;
	}

	~HydfResponseCommand()
	{
	}

	HydfResponseCommand(const HydfResponseCommand& p_objHydfCommand)
	{
		assign(p_objHydfCommand);
	}
	HydfResponseCommand& operator=(const HydfResponseCommand& p_objHydfCommand)
	{
		if (this == &p_objHydfCommand)
			return *this;

		assign(p_objHydfCommand);
		return *this;
	}
	void assign(const HydfResponseCommand& p_objHydfCommand)
	{
		m_objPacketHead = p_objHydfCommand.m_objPacketHead;
		m_objCommandHead = p_objHydfCommand.m_objCommandHead;
		m_nRequestCommandID = p_objHydfCommand.m_nRequestCommandID;
		m_nSuccessdFlag = p_objHydfCommand.m_nSuccessdFlag;
		m_nErrorNo = p_objHydfCommand.m_nErrorNo;
	}

	int getCommand(char* p_pszBuff, unsigned int p_nBuffSize, unsigned int& p_nDataLen) const
	{
		p_nDataLen = 0;
		unsigned int nPos = 0;
		int nRet = m_objPacketHead.getPacketHead(p_pszBuff + p_nDataLen, p_nBuffSize, nPos);
		if ( USR_SUCCESS != nRet)
			return nRet;
		p_nBuffSize -= nPos;
		p_nDataLen += nPos;

		nRet = m_objCommandHead.getCommandHead(p_pszBuff + p_nDataLen, p_nBuffSize, nPos);
		if ( USR_SUCCESS != nRet)
			return nRet;
		p_nBuffSize -= nPos;
		p_nDataLen += nPos;

		if (p_nBuffSize < 12)
			return USR_ERR_SYS_NOT_ENOUGH_MEMORY;

		unsigned int nRequestCommandID = htonl(m_nRequestCommandID);
		memcpy(p_pszBuff + p_nDataLen, (char*)&nRequestCommandID, sizeof(m_nRequestCommandID));
		p_nDataLen += sizeof(m_nRequestCommandID);

		int nSuccessdFlag = htonl(m_nSuccessdFlag);
		memcpy(p_pszBuff + p_nDataLen, (char*)&nSuccessdFlag, sizeof(m_nSuccessdFlag));
		p_nDataLen += sizeof(m_nSuccessdFlag);

		int nErrorNo = htonl(m_nErrorNo);
		memcpy(p_pszBuff + p_nDataLen, (char*)&nErrorNo, sizeof(m_nErrorNo));
		p_nDataLen += sizeof(m_nErrorNo);

		return USR_SUCCESS;
	}

	int parseCommand(const char* p_pszBuff, unsigned int p_nDataLen, unsigned int& p_nConsumeLen)
	{
		p_nConsumeLen = 0;
		unsigned int nPos = 0;
		int nRet = m_objPacketHead.parsePacketHead(p_pszBuff + p_nConsumeLen, p_nDataLen, nPos);
		if ( USR_SUCCESS != nRet)
			return nRet;
		p_nDataLen -= nPos;
		p_nConsumeLen += nPos;
		
		nRet = m_objCommandHead.parseCommandHead(p_pszBuff + p_nConsumeLen, p_nDataLen, nPos);
		if ( USR_SUCCESS != nRet)
			return nRet;
		p_nDataLen -= nPos;
		p_nConsumeLen += nPos;

		if (5 != m_objCommandHead.m_nCommandID)
			return USR_ERR_COMMAND_NOT_EXPECTED;

		if (p_nDataLen < 12)
			return USR_ERR_SYS_BAD_LENGTH;

		memcpy(&m_nRequestCommandID, p_pszBuff + p_nConsumeLen, sizeof(m_nRequestCommandID));
		p_nConsumeLen += sizeof(m_nRequestCommandID);
		m_nRequestCommandID = ntohl(m_nRequestCommandID);

		memcpy(&m_nSuccessdFlag, p_pszBuff + p_nConsumeLen, sizeof(m_nSuccessdFlag));
		p_nConsumeLen += sizeof(m_nSuccessdFlag);
		m_nSuccessdFlag = ntohl(m_nSuccessdFlag);

		memcpy(&m_nErrorNo, p_pszBuff + p_nConsumeLen, sizeof(m_nErrorNo));
		p_nConsumeLen += sizeof(m_nErrorNo);
		m_nErrorNo = ntohl(m_nErrorNo);

		return USR_SUCCESS;
	}
	//private:
	HydfPacketHead    m_objPacketHead;
	HydfCommandHead   m_objCommandHead;

	unsigned int      m_nRequestCommandID;
	int               m_nSuccessdFlag;
	int               m_nErrorNo;
};

class HydfUser
{
public:
	HydfUser()
	{
		memset(m_szSourceID, 0, 32);
		memset(m_szIP, 0, 48);
		m_sPort = 0;
		memset(m_szUserName, 0, 32);
		memset(m_szPassword, 0, 32);
	}

	~HydfUser()
	{
	}

	HydfUser(const HydfUser& p_objHydfUser)
	{
		assign(p_objHydfUser);
	}
	HydfUser& operator=(const HydfUser& p_objHydfUser)
	{
		if (this == &p_objHydfUser)
			return *this;

		assign(p_objHydfUser);
		return *this;
	}
	void assign(const HydfUser& p_objHydfUser)
	{
		memcpy(m_szSourceID, p_objHydfUser.m_szSourceID, 32);
		memcpy(m_szIP, p_objHydfUser.m_szIP, 48);
		m_sPort = p_objHydfUser.m_sPort;
		memcpy(m_szUserName, p_objHydfUser.m_szUserName, 32);
		memcpy(m_szPassword, p_objHydfUser.m_szPassword, 32);
	}

	unsigned int getPayloadLen()const
	{
		unsigned int nLen = sizeof(m_szSourceID) + sizeof(m_szIP) + sizeof(m_sPort) + sizeof(m_szUserName) + sizeof(m_szPassword);
		return nLen;
	}

	int getUser(char* p_pszBuff, unsigned int p_nBuffSize, unsigned int& p_nDataLen) const
	{
		if (p_nBuffSize < 146)
			return USR_ERR_SYS_NOT_ENOUGH_MEMORY;

		unsigned int nPos = 0;
		memcpy(p_pszBuff + nPos, m_szSourceID, 32);
		nPos += 32;

		memcpy(p_pszBuff + nPos, m_szIP, 48);
		nPos += 48;

		unsigned int nPort = htons(m_sPort);
		memcpy(p_pszBuff + p_nDataLen, (char*)&nPort, sizeof(m_sPort));
		nPos += sizeof(m_sPort);

		memcpy(p_pszBuff + nPos, m_szUserName, 32);
		nPos += 32;

		memcpy(p_pszBuff + nPos, m_szPassword, 32);
		nPos += 32;

		p_nDataLen = nPos;
		return USR_SUCCESS;
	}

	int parseUser(const char* p_pszBuff, unsigned int p_nDataLen, unsigned int& p_nConsumeLen)
	{
		if (p_nDataLen < 146)
			return USR_ERR_SYS_BAD_LENGTH;

		p_nConsumeLen = 0;
		memcpy(m_szSourceID, p_pszBuff + p_nConsumeLen, 32);
		p_nConsumeLen += 32;

		memcpy(m_szIP, p_pszBuff + p_nConsumeLen, 48);
		p_nConsumeLen += 48;

		memcpy(&m_sPort, p_pszBuff + p_nConsumeLen, sizeof(m_sPort));
		p_nConsumeLen += sizeof(m_sPort);
		m_sPort = ntohs(m_sPort);

		memcpy(m_szUserName, p_pszBuff + p_nConsumeLen, 32);
		p_nConsumeLen += 32;

		memcpy(m_szPassword, p_pszBuff + p_nConsumeLen, 32);
		p_nConsumeLen += 32;

		return USR_SUCCESS;
	}

//private:
	unsigned char    m_szSourceID[32];
	unsigned char    m_szIP[48];
	unsigned short   m_sPort;
	unsigned char    m_szUserName[32];
	unsigned char    m_szPassword[32];
};

class HydfLoginCommand
{
public:
	HydfLoginCommand()
	{
		int nPayloadLen = m_objUser.getPayloadLen();
		m_objCommandHead.m_nCommandID = 2;
		m_objCommandHead.m_nPayloadLen = nPayloadLen;

		nPayloadLen += sizeof(m_objCommandHead);
		m_objPacketHead.m_nPayloadLen = nPayloadLen;
	}

	~HydfLoginCommand()
	{
	}

	HydfLoginCommand(const HydfLoginCommand& p_objHydfCommand)
	{
		assign(p_objHydfCommand);
	}
	HydfLoginCommand& operator=(const HydfLoginCommand& p_objHydfCommand)
	{
		if (this == &p_objHydfCommand)
			return *this;

		assign(p_objHydfCommand);
		return *this;
	}
	void assign(const HydfLoginCommand& p_objHydfCommand)
	{
		m_objPacketHead = p_objHydfCommand.m_objPacketHead;
		m_objCommandHead = p_objHydfCommand.m_objCommandHead;
		m_objUser = p_objHydfCommand.m_objUser;
	}

	int getCommand(char* p_pszBuff, unsigned int p_nBuffSize, unsigned int& p_nDataLen) const
	{
		p_nDataLen = 0;
		unsigned int nPos = 0;
		int nRet = m_objPacketHead.getPacketHead(p_pszBuff + p_nDataLen, p_nBuffSize, nPos);
		if ( USR_SUCCESS != nRet)
			return nRet;
		p_nBuffSize -= nPos;
		p_nDataLen += nPos;

		nRet = m_objCommandHead.getCommandHead(p_pszBuff + p_nDataLen, p_nBuffSize, nPos);
		if ( USR_SUCCESS != nRet)
			return nRet;
		p_nBuffSize -= nPos;
		p_nDataLen += nPos;

		nRet = m_objUser.getUser(p_pszBuff + p_nDataLen, p_nBuffSize, nPos);
		p_nBuffSize -= nPos;
		p_nDataLen += nPos;

		return USR_SUCCESS;
	}

	int parseCommand(const char* p_pszBuff, unsigned int p_nDataLen, unsigned int& p_nConsumeLen)
	{
		p_nConsumeLen = 0;
		unsigned int nPos = 0;
		int nRet = m_objPacketHead.parsePacketHead(p_pszBuff + p_nConsumeLen, p_nDataLen, nPos);
		if ( USR_SUCCESS != nRet)
			return nRet;
		p_nDataLen -= nPos;
		p_nConsumeLen += nPos;

		nRet = m_objCommandHead.parseCommandHead(p_pszBuff + p_nConsumeLen, p_nDataLen, nPos);
		if ( USR_SUCCESS != nRet)
			return nRet;
		p_nDataLen -= nPos;
		p_nConsumeLen += nPos;

		if (5 != m_objCommandHead.m_nCommandID)
			return USR_ERR_COMMAND_NOT_EXPECTED;

		nRet = m_objUser.parseUser(p_pszBuff + p_nConsumeLen, p_nDataLen, nPos);
		if ( USR_SUCCESS != nRet)
			return nRet;
		p_nDataLen -= nPos;
		p_nConsumeLen += nPos;

		return USR_SUCCESS;
	}

	//private:
	HydfPacketHead    m_objPacketHead;
	HydfCommandHead   m_objCommandHead;

	HydfUser          m_objUser;
};

class HydfLogoutCommand
{
public:
	HydfLogoutCommand()
	{
		int nPayloadLen = m_objUser.getPayloadLen();
		m_objCommandHead.m_nCommandID = 3;
		m_objCommandHead.m_nPayloadLen = nPayloadLen;

		nPayloadLen += sizeof(m_objCommandHead);
		m_objPacketHead.m_nPayloadLen = nPayloadLen;
	}

	~HydfLogoutCommand()
	{
	}

	HydfLogoutCommand(const HydfLogoutCommand& p_objHydfCommand)
	{
		assign(p_objHydfCommand);
	}
	HydfLogoutCommand& operator=(const HydfLogoutCommand& p_objHydfCommand)
	{
		if (this == &p_objHydfCommand)
			return *this;

		assign(p_objHydfCommand);
		return *this;
	}
	void assign(const HydfLogoutCommand& p_objHydfCommand)
	{
		m_objPacketHead = p_objHydfCommand.m_objPacketHead;
		m_objCommandHead = p_objHydfCommand.m_objCommandHead;
		m_objUser = p_objHydfCommand.m_objUser;
	}

	int getCommand(char* p_pszBuff, unsigned int p_nBuffSize, unsigned int& p_nDataLen) const
	{
		p_nDataLen = 0;
		unsigned int nPos = 0;
		int nRet = m_objPacketHead.getPacketHead(p_pszBuff + p_nDataLen, p_nBuffSize, nPos);
		if ( USR_SUCCESS != nRet)
			return nRet;
		p_nBuffSize -= nPos;
		p_nDataLen += nPos;

		nRet = m_objCommandHead.getCommandHead(p_pszBuff + p_nDataLen, p_nBuffSize, nPos);
		if ( USR_SUCCESS != nRet)
			return nRet;
		p_nBuffSize -= nPos;
		p_nDataLen += nPos;

		nRet = m_objUser.getUser(p_pszBuff + p_nDataLen, p_nBuffSize, nPos);
		p_nBuffSize -= nPos;
		p_nDataLen += nPos;

		return USR_SUCCESS;
	}

	int parseCommand(const char* p_pszBuff, unsigned int p_nDataLen, unsigned int& p_nConsumeLen)
	{
		p_nConsumeLen = 0;
		unsigned int nPos = 0;
		int nRet = m_objPacketHead.parsePacketHead(p_pszBuff + p_nConsumeLen, p_nDataLen, nPos);
		if ( USR_SUCCESS != nRet)
			return nRet;
		p_nDataLen -= nPos;
		p_nConsumeLen += nPos;

		nRet = m_objCommandHead.parseCommandHead(p_pszBuff + p_nConsumeLen, p_nDataLen, nPos);
		if ( USR_SUCCESS != nRet)
			return nRet;
		p_nDataLen -= nPos;
		p_nConsumeLen += nPos;

		if (5 != m_objCommandHead.m_nCommandID)
			return USR_ERR_COMMAND_NOT_EXPECTED;

		nRet = m_objUser.parseUser(p_pszBuff + p_nConsumeLen, p_nDataLen, nPos);
		if ( USR_SUCCESS != nRet)
			return nRet;
		p_nDataLen -= nPos;
		p_nConsumeLen += nPos;

		return USR_SUCCESS;
	}

	//private:
	HydfPacketHead    m_objPacketHead;
	HydfCommandHead   m_objCommandHead;

	HydfUser          m_objUser;
};

class HydfGetAreaTemperatureCommand
{
public:
	HydfGetAreaTemperatureCommand()
	{
		m_objCommandHead.m_nCommandID = 20001;
		m_nThermalCommandID = 19;
		m_nParam = 0;
	}

	~HydfGetAreaTemperatureCommand()
	{
	}

	HydfGetAreaTemperatureCommand(const HydfGetAreaTemperatureCommand& p_objHydfCommand)
	{
		assign(p_objHydfCommand);
	}
	HydfGetAreaTemperatureCommand& operator=(const HydfGetAreaTemperatureCommand& p_objHydfCommand)
	{
		if (this == &p_objHydfCommand)
			return *this;

		assign(p_objHydfCommand);
		return *this;
	}
	void assign(const HydfGetAreaTemperatureCommand& p_objHydfCommand)
	{
		m_objPacketHead = p_objHydfCommand.m_objPacketHead;
		m_objCommandHead = p_objHydfCommand.m_objCommandHead;
		m_nThermalCommandID = p_objHydfCommand.m_nThermalCommandID;
		m_nParam = p_objHydfCommand.m_nParam;
	}

	int getCommand(char* p_pszBuff, unsigned int p_nBuffSize, unsigned int& p_nDataLen)
	{
		char szInfo[64] = {0};
		sprintf(szInfo, "%u,%d", m_nThermalCommandID, m_nParam);
		unsigned int nPayloadLen = strlen(szInfo) + 1;

		m_objCommandHead.m_nPayloadLen = nPayloadLen;
		m_objPacketHead.m_nPayloadLen =  nPayloadLen + sizeof(m_objCommandHead);

		p_nDataLen = 0;
		unsigned int nPos = 0;
		int nRet = m_objPacketHead.getPacketHead(p_pszBuff + p_nDataLen, p_nBuffSize, nPos);
		if ( USR_SUCCESS != nRet)
			return nRet;
		p_nBuffSize -= nPos;
		p_nDataLen += nPos;

		nRet = m_objCommandHead.getCommandHead(p_pszBuff + p_nDataLen, p_nBuffSize, nPos);
		if ( USR_SUCCESS != nRet)
			return nRet;
		p_nBuffSize -= nPos;
		p_nDataLen += nPos;

		if (p_nBuffSize < nPayloadLen)
			return USR_ERR_SYS_NOT_ENOUGH_MEMORY;

		memcpy(p_pszBuff + p_nDataLen, szInfo, nPayloadLen);
		p_nBuffSize -= nPayloadLen;
		p_nDataLen += nPayloadLen;

		return USR_SUCCESS;
	}

	int parseCommand(const char* p_pszBuff, unsigned int p_nDataLen, unsigned int& p_nConsumeLen)
	{
		p_nConsumeLen = 0;
		unsigned int nPos = 0;
		int nRet = m_objPacketHead.parsePacketHead(p_pszBuff + p_nConsumeLen, p_nDataLen, nPos);
		if ( USR_SUCCESS != nRet)
			return nRet;
		p_nDataLen -= nPos;
		p_nConsumeLen += nPos;

		nRet = m_objCommandHead.parseCommandHead(p_pszBuff + p_nConsumeLen, p_nDataLen, nPos);
		if ( USR_SUCCESS != nRet)
			return nRet;
		p_nDataLen -= nPos;
		p_nConsumeLen += nPos;

		if (20001 != m_objCommandHead.m_nCommandID)
			return USR_ERR_COMMAND_NOT_EXPECTED;

		char szInfo[64] = {0};
		memcpy(szInfo, p_pszBuff + p_nConsumeLen, m_objCommandHead.m_nPayloadLen);
		p_nDataLen -= m_objCommandHead.m_nPayloadLen;
		p_nConsumeLen += m_objCommandHead.m_nPayloadLen;

		//
		//19(子命令号)，4396(最高温的100倍)，8873(原始数据大小)，404,478(坐标)
		//原始数据是通过探测器采样后模数转换的数值，这个数值是用于计算温度的变量参数。
		int nPrimaryData = 0;
		int nX = 0;
		int nY = 0;
		sscanf(szInfo, "%u,%d,%d,%d,%d", &m_nThermalCommandID, &m_nParam, &nPrimaryData, &nX, &nY);
		if (19 != m_nThermalCommandID)
			return USR_ERR_COMMAND_NOT_EXPECTED;

		return USR_SUCCESS;
	}
	//private:
	HydfPacketHead    m_objPacketHead;
	HydfCommandHead   m_objCommandHead;

	unsigned int	 m_nThermalCommandID;
	int				 m_nParam;  //sdk->thermal:区域ID，thermal->sdk:区域最高温的100倍
};

class HydfSdkImpl
{
public:
	HydfSdkImpl(void)
	{
		m_nTimeOut = 5000;
	}
	virtual ~HydfSdkImpl(void){}

	void SetAddr(const char* p_pszIP, const int p_nPort)
	{
		m_AccessAddr.SetIP(p_pszIP);
		m_AccessAddr.SetPORT(p_nPort);
	}
	void SetUserInfo(const char* p_pszName, const char* p_pszPwd)
	{
		if (NULL == p_pszName || NULL == p_pszPwd)
			return ;

		if (strlen(p_pszName) >= 32 || strlen(p_pszPwd) >= 32)
			return ;

		strcpy((char*)(m_HydfUser.m_szUserName), p_pszName);
		strcpy((char*)(m_HydfUser.m_szPassword), p_pszPwd);
	}

	void SetTimeout(int p_nTimeout)
	{
		m_nTimeOut = p_nTimeout;
	}

	int Open()
	{
		return Login(m_Socket);
	}
	void Close()
	{
		Logout(m_Socket);
	}

public:
	int GetAreaTemperature(const unsigned int p_nAreaID, float& p_nTemperature)
	{
		HydfGetAreaTemperatureCommand reqCmd;
		reqCmd.m_nParam = p_nAreaID;
		reqCmd.m_objPacketHead.m_sSessionID = m_nSessionID;

		unsigned int nDataLen = 0;
		int nRet = reqCmd.getCommand(m_szMsgBuff, HYDF_MSG_BUFF_SIZE, nDataLen);
		if ( USR_SUCCESS != nRet)
			return nRet;

		nRet = CmdCommunicating(m_szMsgBuff, nDataLen, m_szMsgBuff, HYDF_MSG_BUFF_SIZE, nDataLen);
		if (USR_SUCCESS != nRet)
		{
			return nRet;
		}

		unsigned int nConsumeLen = 0;
		HydfGetAreaTemperatureCommand respCmd;
		nRet = respCmd.parseCommand(m_szMsgBuff, nDataLen, nConsumeLen);
		if (USR_SUCCESS != nRet)
		{
			return nRet;
		}
		
		p_nTemperature = respCmd.m_nParam/100.0;

		return USR_SUCCESS;
	}

private:
	int Login(TcUnsSocket& tcSocket)
	{
		int nRet = tcSocket.Open();
		if ( USR_SUCCESS != nRet)
			return nRet;

		nRet = tcSocket.Connect(m_AccessAddr.GetIP(), m_AccessAddr.GetPORT(), m_nTimeOut);
		if ( USR_SUCCESS != nRet)
		{
			tcSocket.Close();
			return nRet;
		}

		unsigned int nDataLen = 0;
		HydfLoginCommand reqCmd;
		reqCmd.m_objUser = m_HydfUser;
		nRet = reqCmd.getCommand(m_szMsgBuff, HYDF_MSG_BUFF_SIZE, nDataLen);
		if ( USR_SUCCESS != nRet)
			return nRet;

		nRet = CmdCommunicating(m_szMsgBuff, nDataLen, m_szMsgBuff, HYDF_MSG_BUFF_SIZE, nDataLen);
		if (USR_SUCCESS != nRet)
		{
			return nRet;
		}

		unsigned int nConsumeLen = 0;
		HydfResponseCommand respCmd;
		nRet = respCmd.parseCommand(m_szMsgBuff, nDataLen, nConsumeLen);
		if ( USR_SUCCESS != nRet)
			return nRet;

		if (reqCmd.m_objCommandHead.m_nCommandID != respCmd.m_nRequestCommandID)
			return USR_ERR_COMMAND_NOT_EXPECTED;

		m_nSessionID = respCmd.m_objPacketHead.m_sSessionID;

		return USR_SUCCESS;
	}

	int Logout(TcUnsSocket& tcSocket)
	{
		HydfLogoutCommand reqCmd;
		reqCmd.m_objUser = m_HydfUser;
		reqCmd.m_objPacketHead.m_sSessionID = m_nSessionID;

		unsigned int nDataLen = 0;
		int nRet = reqCmd.getCommand(m_szMsgBuff, HYDF_MSG_BUFF_SIZE, nDataLen);
		if (USR_SUCCESS != nRet)
		{
			return nRet;
		}

		nRet = CmdCommunicating(m_szMsgBuff, nDataLen, m_szMsgBuff, HYDF_MSG_BUFF_SIZE, nDataLen);
		if (USR_SUCCESS != nRet)
		{
			return nRet;
		}
		unsigned int nConsumeLen = 0;
		HydfResponseCommand respCmd;
		nRet = respCmd.parseCommand(m_szMsgBuff, nDataLen, nConsumeLen);
		if ( USR_SUCCESS != nRet)
			return nRet;

		return USR_SUCCESS;
	}

	int CmdCommunicating(const char* reqCmd, unsigned int reqCmdLen, char* respCmd, unsigned int respCmdSize, unsigned int& recvLen)
	{
		int nRet = sendData(reqCmd, reqCmdLen, m_nTimeOut);
		if ( USR_SUCCESS != nRet)
		{
			m_Socket.Close();
			return nRet;
		}

		nRet = recvPacket(respCmd, respCmdSize, recvLen, m_nTimeOut);
		if ( USR_SUCCESS != nRet)
		{
			m_Socket.Close();
			return nRet;
		}

		return USR_SUCCESS;
	}

	int sendData(const char* psData, unsigned int dataLen, const int nTimeOut)
	{
		unsigned int nPos = 0;
		unsigned int nDataLen = dataLen;
		while (nDataLen > 0)
		{
			int nSendLen = m_Socket.SendTcp(psData + nPos, nDataLen, nTimeOut);
			if (0 > nSendLen)
				return USR_ERR_NETWORKIO_SEND_FAILED;

			nPos += nSendLen;
			nDataLen -= nSendLen;
		}

		return USR_SUCCESS;
	}

	int recvPacket(char* psBuff, const int nSize, unsigned int& p_nRecvLen, const int nTimeout)
	{
		p_nRecvLen = 0;
		//recv packet head
		int nRet = recvData(psBuff, nSize, HYDF_PACKET_HEAD_LEN, nTimeout);
		if ( USR_SUCCESS != nRet)
			return nRet;
		p_nRecvLen += HYDF_PACKET_HEAD_LEN;

		//parse packet head
		unsigned int nCousumeLen = 0;
		HydfPacketHead packetHead;
		nRet = packetHead.parsePacketHead(psBuff, HYDF_PACKET_HEAD_LEN, nCousumeLen);
		if (USR_SUCCESS != nRet)
			return nRet;

		//recv packet payload
		nRet = recvData(psBuff + HYDF_PACKET_HEAD_LEN, nSize - HYDF_PACKET_HEAD_LEN, packetHead.m_nPayloadLen, nTimeout);
		if ( USR_SUCCESS != nRet)
			return nRet;
		p_nRecvLen += packetHead.m_nPayloadLen;

		return USR_SUCCESS;
	}

	int recvData(char* psBuff, const int nSize, const int nExpectDataLen, const int nTimeout)
	{
		if (nSize < nExpectDataLen)
			return USR_ERR_SYS_NOT_ENOUGH_MEMORY;

		int nRecvLen = 0;
		while ( nRecvLen < nExpectDataLen )
		{
			int nRecv = m_Socket.RecvTcp(psBuff + nRecvLen, nExpectDataLen - nRecvLen, nTimeout);
			if (nRecv < USR_SUCCESS)
			{
				return nRecv;
			}

			nRecvLen += nRecv;
		}

		return USR_SUCCESS;
	}

private:
	HydfSdkImpl(const HydfSdkImpl& p_objHydfSdkImpl);
	HydfSdkImpl& operator=(const HydfSdkImpl& p_objHydfSdkImpl);

private:
	TcUnsSocket			m_Socket;				//连接socket
	TcInetAddr			m_AccessAddr;			//服务器地址
	int					m_nTimeOut;				//超时时间

	HydfUser			m_HydfUser;
	bool				m_bOpen;				//连接标记
	unsigned short		m_nSessionID;

	char				m_szMsgBuff[HYDF_MSG_BUFF_SIZE];	//消息接收缓存
	TcUnsMutex			m_mutex;				//资源锁
};


HydfSdk::HydfSdk(void)
{
	m_pHydfSdkImpl = new HydfSdkImpl();
}

HydfSdk::~HydfSdk(void)
{
	m_pHydfSdkImpl->Close();
	delete m_pHydfSdkImpl;
}

void HydfSdk::SetAddr(const char* p_pszIP, const int p_nPort)
{
	m_pHydfSdkImpl->SetAddr(p_pszIP, p_nPort);
}

void HydfSdk::SetUserInfo(const char* p_pszName, const char* p_pszPwd)
{
	m_pHydfSdkImpl->SetUserInfo(p_pszName, p_pszPwd);
}

void HydfSdk::SetTimeout(int p_nTimeout)
{
	m_pHydfSdkImpl->SetTimeout(p_nTimeout);
}

int HydfSdk::Open()
{
	m_pHydfSdkImpl->Open();
}

void HydfSdk::Close()
{
	m_pHydfSdkImpl->Close();
}

int HydfSdk::GetAreaTemperature(const unsigned int p_nAreaID, float& p_nTemperature)
{
	m_pHydfSdkImpl->GetAreaTemperature(p_nAreaID, p_nTemperature);
}
