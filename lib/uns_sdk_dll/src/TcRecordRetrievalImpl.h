// #ifndef _TC_RECORD_RETRIEVAL_IMPL_H_
// #define _TC_RECORD_RETRIEVAL_IMPL_H_
// 
// #include "TcMediaSdkImpl.h"
// #include "UsrDomain.h"
// 
// class TcRecordRetrievalImpl : public TcMediaSdkImpl
// {
// public:
// 	TcRecordRetrievalImpl(void);
// 	virtual ~TcRecordRetrievalImpl(void);
// 	
// 	virtual int StartStorageRetrieval(const TsRetrievalInfo& retrievalInfo, bool skipSpace, unsigned int& recordBeginTime);
// 	virtual void StopStorageRetrieval();
// 
// 	virtual int RetrievalCtrl(TeRetrievalCtrlType retrievalCtrlType, double ctrlParam);
// 
// private:
// 	virtual int RequestMedia(TcUnsSocket& tcSocket, unsigned short dataChannelID);
// 	virtual int CloseMedia(TcUnsSocket& tcSocket);
// 
// private:
// 	TcRecordRetrievalImpl(const TcRecordRetrievalImpl& p_objTcRecordRetrievalImpl);
// 	TcRecordRetrievalImpl& operator=(const TcRecordRetrievalImpl& p_objTcRecordRetrievalImpl);
// 
// private:
// 	TsRetrievalInfo			tsRetrievalInfo;
// 	bool					bSkipSpace;
//  	unsigned short			nRetrievalID;
// 	TeRetrievalCtrlType		teRetrievalCtrlType;
// 	double					dCtrlParam;
// 
// 	unsigned int			nRecordBeginTime;
// };
// 
// #endif //_TC_RECORD_RETRIEVAL_IMPL_H_