
// PipeVideoDemoDlg.h: 头文件
//

#pragma once
#include "../common/protocpp/SrodPipeVideoDefine.pb.h"
#include "../common/protocpp/SrodPlaybackDefine.pb.h"
#include "../common/protocpp/SrodDeviceDefine.pb.h"


// CPipeVideoDemoDlg 对话框
class CPipeVideoDemoDlg : public CDialogEx
{
// 构造
public:
	CPipeVideoDemoDlg(CWnd* pParent = nullptr);	// 标准构造函数

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_PIPEVIDEODEMO_DIALOG };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 支持


// 实现
protected:
	HICON m_hIcon;

	// 生成的消息映射函数
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedButtonOpenRecord();
	afx_msg void OnBnClickedButtonPlay();
	afx_msg void OnBnClickedButtonStop();
	afx_msg void OnBnClickedButtonSlower();
	afx_msg void OnBnClickedButtonFaster();
	afx_msg void OnBnClickedButtonSnapshot();
	afx_msg void OnBnClickedButtonPause();

private:
	Srod::PipeVideo::VideoRecord m_record;
	CStatic m_stVideo;
	CSliderCtrl m_slider;
	CStatic m_stPlayTime;
	CStatic m_stRate;
	int m_rate;
public:
	void OnCB(int handle, int type, int error, void* pInParam, int inLength, void* pOutParam, int* outLength);
private:
	void UpdatePlaybackUI(Srod::Playback::PlaybackStatus& playbackStatus);
	void UpdateCableCarAttributeUI(Srod::Device::CableCarAttribute& cableCarAttribute);
	void UpdateCableCarStatusUI(Srod::Device::CableCarStatus& cableCarStatus);
	void UpdateCarAttributeUI(Srod::Device::CarAttribute& carAttribute);
	void UpdateCarStatusUI(Srod::Device::CarStatus& carStatus);
	void UpdatePtzAttributeUI(Srod::Device::PtzAttribute& ptzAttribute);
	void UpdatePtzStatusUI(Srod::Device::PtzStatus& ptzStatus);
	CEdit m_edtUserName;
	CEdit m_edtPassword;
public:
	afx_msg void OnBnClickedButtonLogin();
	afx_msg void OnBnClickedButtonLogout();
	afx_msg void OnBnClickedButtonGetUserList();
private:
	CEdit m_edtInputParam;
	CEdit m_edtOutputParam;
public:
	afx_msg void OnBnClickedButtonGenMachineCode();
	afx_msg void OnBnClickedButtonRegister();
	afx_msg void OnBnClickedButtonGetRecordList();
	afx_msg void OnBnClickedButtonCreateRecord();
	afx_msg void OnBnClickedButtonDeleteRecord();
	afx_msg void OnBnClickedButtonGetImageList();
	afx_msg void OnBnClickedButtonCreateImage();
	afx_msg void OnBnClickedButtonDeleteImage();
	afx_msg void OnBnClickedButtonGetBugList();
	afx_msg void OnBnClickedButtonCreateBug();
	afx_msg void OnBnClickedButtonDeleteBug();
	afx_msg void OnBnClickedButtonUpdateBug();
	afx_msg void OnBnClickedButtonGetTitleList();
	afx_msg void OnBnClickedButtonCreateTitle();
	afx_msg void OnBnClickedButtonDeleteTitle();
	afx_msg void OnBnClickedButtonUpdateTitle();
	afx_msg void OnBnClickedButtonGetVideoOsdList();
	afx_msg void OnBnClickedButtonCreateVideoOsd();
	afx_msg void OnBnClickedButtonDeleteVideoOsd();
	afx_msg void OnBnClickedButtonUpdateVideoOsd();
	afx_msg void OnBnClickedButtonLoadConfig();
	afx_msg void OnBnClickedButtonSaveConfig();
	afx_msg void OnBnClickedButtonOpenDevice();
	afx_msg void OnBnClickedButtonCloseDevice();
	afx_msg void OnBnClickedButtonStartLive();
	afx_msg void OnBnClickedButtonStopLive();
	afx_msg void OnBnClickedButtonStartRecord();
	afx_msg void OnBnClickedButtonStopRecord();
	afx_msg void OnBnClickedButtonPauseRecord();
	afx_msg void OnBnClickedButtonResumeRecord();
	afx_msg void OnBnClickedButtonLiveSnapshot();
private:
	CStatic m_stLiveVideo;
	CEdit m_edtCableCarStatus;
	CEdit m_edtCarStatus;
	CEdit m_edtPtzStatus;
	CEdit m_edtCableCarAttribute;
	CEdit m_edtCarAttribute;
	CEdit m_edtPtzAttribute;
public:
	afx_msg void OnNMReleasedcaptureSlider(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg LRESULT OnPlaybackEnd(WPARAM, LPARAM);
};
