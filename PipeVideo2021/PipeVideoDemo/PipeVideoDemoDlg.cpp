
// PipeVideoDemoDlg.cpp: 实现文件
//

#include "pch.h"
#include "framework.h"
#include "PipeVideoDemo.h"
#include "PipeVideoDemoDlg.h"
#include "afxdialogex.h"
#include "../include/SrodPipeVideoApi.h"
#include "../include/SrodLicenseApi.h"
#include "../include/SrodCallback.h"
#include <chrono>
#include "../common/protocpp/SrodLicenseDefine.pb.h"
#include "../common/protocpp/SrodPlaybackDefine.pb.h"
#include "../common/protocpp/SrodDeviceDefine.pb.h"
#include "../common/protocpp/SrodCallbackType.pb.h"
#include "../utility/StringHelper.h"
#include "PV.h"
#include "../pbjson/include/pbjson.hpp"
#include "../common/protocpp/SrodError.pb.h"

using namespace std;

#ifdef _DEBUG
    #define new DEBUG_NEW
#endif

#define WM_PLAYBACK_END (WM_USER + 100)

#define MAX_BUF_SIZE 10240

int CALLBACK PipeVideoCallback(
    void* pUser,
    int handle,
    int type,
    int error,
    void* pInParam,
    int inLength,
    void* pOutParam,
    int* outLength
)
{
    CPipeVideoDemoDlg* pDlg = (CPipeVideoDemoDlg*)pUser;
    pDlg->OnCB(handle, type, error, pInParam, inLength, pOutParam, outLength);
    return 0;
}

int CALLBACK MediaPlaybackCallback(
    void* pUser,
    int handle,
    int type,
    int error,
    void* pInParam,
    int inLength,
    void* pOutParam,
    int* outLength
)
{
	CPipeVideoDemoDlg* pDlg = (CPipeVideoDemoDlg*)pUser;
	pDlg->OnCB(handle, type, error, pInParam, inLength, pOutParam, outLength);
	return 0;
}



// 用于应用程序“关于”菜单项的 CAboutDlg 对话框

class CAboutDlg : public CDialogEx
{
public:
    CAboutDlg();

    // 对话框数据
#ifdef AFX_DESIGN_TIME
    enum { IDD = IDD_ABOUTBOX };
#endif

protected:
    virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

    // 实现
protected:
    DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialogEx(IDD_ABOUTBOX)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()


// CPipeVideoDemoDlg 对话框



CPipeVideoDemoDlg::CPipeVideoDemoDlg(CWnd* pParent /*=nullptr*/)
    : CDialogEx(IDD_PIPEVIDEODEMO_DIALOG, pParent)
{
    m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
	m_rate = 1000;

}

void CPipeVideoDemoDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_STATIC_VIDEO, m_stVideo);
	DDX_Control(pDX, IDC_SLIDER, m_slider);
	DDX_Control(pDX, IDC_STATIC_TIME, m_stPlayTime);
	DDX_Control(pDX, IDC_STATIC_RATE, m_stRate);
	DDX_Control(pDX, IDC_EDIT_USERNAME, m_edtUserName);
	DDX_Control(pDX, IDC_EDIT_PASSWORD, m_edtPassword);
	DDX_Control(pDX, IDC_EDIT_INPUT_PARAM, m_edtInputParam);
	DDX_Control(pDX, IDC_EDIT_OUTPUT_PARAM, m_edtOutputParam);
	DDX_Control(pDX, IDC_STATIC_LIVE_VIDEO, m_stLiveVideo);
	DDX_Control(pDX, IDC_EDIT_CABLE_CAR_STATUS, m_edtCableCarStatus);
	DDX_Control(pDX, IDC_EDIT_CAR_STATUS, m_edtCarStatus);
	DDX_Control(pDX, IDC_EDIT_PTZ_STATUS, m_edtPtzStatus);
	DDX_Control(pDX, IDC_EDIT_CABLE_CAR_ATTRIBUTE, m_edtCableCarAttribute);
	DDX_Control(pDX, IDC_EDIT_CAR_ATTRIBUTE, m_edtCarAttribute);
	DDX_Control(pDX, IDC_EDIT_PTZ_ATTRIBUTE, m_edtPtzAttribute);
}

BEGIN_MESSAGE_MAP(CPipeVideoDemoDlg, CDialogEx)
    ON_WM_SYSCOMMAND()
    ON_WM_PAINT()
    ON_WM_QUERYDRAGICON()
    ON_BN_CLICKED(IDC_BUTTON_OPEN_RECORD, &CPipeVideoDemoDlg::OnBnClickedButtonOpenRecord)
    ON_BN_CLICKED(IDC_BUTTON_PLAY, &CPipeVideoDemoDlg::OnBnClickedButtonPlay)
    ON_BN_CLICKED(IDC_BUTTON_STOP, &CPipeVideoDemoDlg::OnBnClickedButtonStop)
    ON_BN_CLICKED(IDC_BUTTON_SLOWER, &CPipeVideoDemoDlg::OnBnClickedButtonSlower)
    ON_BN_CLICKED(IDC_BUTTON_FASTER, &CPipeVideoDemoDlg::OnBnClickedButtonFaster)
    ON_BN_CLICKED(IDC_BUTTON_SNAPSHOT, &CPipeVideoDemoDlg::OnBnClickedButtonSnapshot)
    ON_BN_CLICKED(IDC_BUTTON_PAUSE, &CPipeVideoDemoDlg::OnBnClickedButtonPause)
    ON_BN_CLICKED(IDC_BUTTON_LOGIN, &CPipeVideoDemoDlg::OnBnClickedButtonLogin)
    ON_BN_CLICKED(IDC_BUTTON_LOGOUT, &CPipeVideoDemoDlg::OnBnClickedButtonLogout)
    ON_BN_CLICKED(IDC_BUTTON_GET_USER_LIST, &CPipeVideoDemoDlg::OnBnClickedButtonGetUserList)
    ON_BN_CLICKED(IDC_BUTTON_GEN_MACHINE_CODE, &CPipeVideoDemoDlg::OnBnClickedButtonGenMachineCode)
    ON_BN_CLICKED(IDC_BUTTON_REGISTER, &CPipeVideoDemoDlg::OnBnClickedButtonRegister)
    ON_BN_CLICKED(IDC_BUTTON_GET_RECORD_LIST, &CPipeVideoDemoDlg::OnBnClickedButtonGetRecordList)
    ON_BN_CLICKED(IDC_BUTTON_CREATE_RECORD, &CPipeVideoDemoDlg::OnBnClickedButtonCreateRecord)
    ON_BN_CLICKED(IDC_BUTTON_DELETE_RECORD, &CPipeVideoDemoDlg::OnBnClickedButtonDeleteRecord)
    ON_BN_CLICKED(IDC_BUTTON_GET_IMAGE_LIST, &CPipeVideoDemoDlg::OnBnClickedButtonGetImageList)
    ON_BN_CLICKED(IDC_BUTTON_CREATE_IMAGE, &CPipeVideoDemoDlg::OnBnClickedButtonCreateImage)
    ON_BN_CLICKED(IDC_BUTTON_DELETE_IMAGE, &CPipeVideoDemoDlg::OnBnClickedButtonDeleteImage)
	ON_BN_CLICKED(IDC_BUTTON_GET_BUG_LIST, &CPipeVideoDemoDlg::OnBnClickedButtonGetBugList)
	ON_BN_CLICKED(IDC_BUTTON_CREATE_BUG, &CPipeVideoDemoDlg::OnBnClickedButtonCreateBug)
	ON_BN_CLICKED(IDC_BUTTON_DELETE_BUG, &CPipeVideoDemoDlg::OnBnClickedButtonDeleteBug)
	ON_BN_CLICKED(IDC_BUTTON_UPDATE_BUG, &CPipeVideoDemoDlg::OnBnClickedButtonUpdateBug)
	ON_BN_CLICKED(IDC_BUTTON_GET_TITLE_LIST, &CPipeVideoDemoDlg::OnBnClickedButtonGetTitleList)
	ON_BN_CLICKED(IDC_BUTTON_CREATE_TITLE, &CPipeVideoDemoDlg::OnBnClickedButtonCreateTitle)
	ON_BN_CLICKED(IDC_BUTTON_DELETE_TITLE, &CPipeVideoDemoDlg::OnBnClickedButtonDeleteTitle)
	ON_BN_CLICKED(IDC_BUTTON_UPDATE_TITLE, &CPipeVideoDemoDlg::OnBnClickedButtonUpdateTitle)
	ON_BN_CLICKED(IDC_BUTTON_GET_VIDEO_OSD_LIST, &CPipeVideoDemoDlg::OnBnClickedButtonGetVideoOsdList)
	ON_BN_CLICKED(IDC_BUTTON_CREATE_VIDEO_OSD, &CPipeVideoDemoDlg::OnBnClickedButtonCreateVideoOsd)
	ON_BN_CLICKED(IDC_BUTTON_DELETE_VIDEO_OSD, &CPipeVideoDemoDlg::OnBnClickedButtonDeleteVideoOsd)
	ON_BN_CLICKED(IDC_BUTTON_UPDATE_VIDEO_OSD, &CPipeVideoDemoDlg::OnBnClickedButtonUpdateVideoOsd)
	ON_BN_CLICKED(IDC_BUTTON_LOAD_CONFIG, &CPipeVideoDemoDlg::OnBnClickedButtonLoadConfig)
	ON_BN_CLICKED(IDC_BUTTON_SAVE_CONFIG, &CPipeVideoDemoDlg::OnBnClickedButtonSaveConfig)
	ON_BN_CLICKED(IDC_BUTTON_OPEN_DEVICE, &CPipeVideoDemoDlg::OnBnClickedButtonOpenDevice)
	ON_BN_CLICKED(IDC_BUTTON_CLOSE_DEVICE, &CPipeVideoDemoDlg::OnBnClickedButtonCloseDevice)
	ON_BN_CLICKED(IDC_BUTTON_START_LIVE, &CPipeVideoDemoDlg::OnBnClickedButtonStartLive)
	ON_BN_CLICKED(IDC_BUTTON_STOP_LIVE, &CPipeVideoDemoDlg::OnBnClickedButtonStopLive)
	ON_BN_CLICKED(IDC_BUTTON_START_RECORD, &CPipeVideoDemoDlg::OnBnClickedButtonStartRecord)
	ON_BN_CLICKED(IDC_BUTTON_STOP_RECORD, &CPipeVideoDemoDlg::OnBnClickedButtonStopRecord)
	ON_BN_CLICKED(IDC_BUTTON_PAUSE_RECORD, &CPipeVideoDemoDlg::OnBnClickedButtonPauseRecord)
	ON_BN_CLICKED(IDC_BUTTON_RESUME_RECORD, &CPipeVideoDemoDlg::OnBnClickedButtonResumeRecord)
	ON_BN_CLICKED(IDC_BUTTON_LIVE_SNAPSHOT, &CPipeVideoDemoDlg::OnBnClickedButtonLiveSnapshot)
	ON_NOTIFY(NM_RELEASEDCAPTURE, IDC_SLIDER, &CPipeVideoDemoDlg::OnNMReleasedcaptureSlider)
	ON_MESSAGE(WM_PLAYBACK_END, &CPipeVideoDemoDlg::OnPlaybackEnd)
END_MESSAGE_MAP()


// CPipeVideoDemoDlg 消息处理程序

BOOL CPipeVideoDemoDlg::OnInitDialog()
{
    CDialogEx::OnInitDialog();

    // 将“关于...”菜单项添加到系统菜单中。

    // IDM_ABOUTBOX 必须在系统命令范围内。
    ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
    ASSERT(IDM_ABOUTBOX < 0xF000);

    CMenu* pSysMenu = GetSystemMenu(FALSE);
    if (pSysMenu != nullptr)
    {
        BOOL bNameValid;
        CString strAboutMenu;
        bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
        ASSERT(bNameValid);
        if (!strAboutMenu.IsEmpty())
        {
            pSysMenu->AppendMenu(MF_SEPARATOR);
            pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
        }
    }

    // 设置此对话框的图标。  当应用程序主窗口不是对话框时，框架将自动
    //  执行此操作
    SetIcon(m_hIcon, TRUE);			// 设置大图标
    SetIcon(m_hIcon, FALSE);		// 设置小图标

    // TODO: 在此添加额外的初始化代码
    int ret = 0;
    int length = MAX_BUF_SIZE;
    ret = PV::Instance()->Init();
	ret = PV::Instance()->StartService(PipeVideoCallback, this);

    return TRUE;  // 除非将焦点设置到控件，否则返回 TRUE
}

void CPipeVideoDemoDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
    if ((nID & 0xFFF0) == IDM_ABOUTBOX)
    {
        CAboutDlg dlgAbout;
        dlgAbout.DoModal();
    }
    else
        CDialogEx::OnSysCommand(nID, lParam);
}

// 如果向对话框添加最小化按钮，则需要下面的代码
//  来绘制该图标。  对于使用文档/视图模型的 MFC 应用程序，
//  这将由框架自动完成。

void CPipeVideoDemoDlg::OnPaint()
{
    if (IsIconic())
    {
        CPaintDC dc(this); // 用于绘制的设备上下文

        SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

        // 使图标在工作区矩形中居中
        int cxIcon = GetSystemMetrics(SM_CXICON);
        int cyIcon = GetSystemMetrics(SM_CYICON);
        CRect rect;
        GetClientRect(&rect);
        int x = (rect.Width() - cxIcon + 1) / 2;
        int y = (rect.Height() - cyIcon + 1) / 2;

        // 绘制图标
        dc.DrawIcon(x, y, m_hIcon);
    }
    else
        CDialogEx::OnPaint();
}

//当用户拖动最小化窗口时系统调用此函数取得光标
//显示。
HCURSOR CPipeVideoDemoDlg::OnQueryDragIcon()
{
    return static_cast<HCURSOR>(m_hIcon);
}


void CPipeVideoDemoDlg::OnBnClickedButtonOpenRecord()
{
    // TODO: 在此添加控件通知处理程序代码

	OnBnClickedButtonStop();

	CString str;
	m_edtInputParam.GetWindowText(str);
	if (str.IsEmpty())
	{
		CString strError;
		strError.LoadString(IDS_INPUT_PARAM_MUST_NOT_BE_NULL);
		MessageBox(strError);
		return;
	}
	string strJson = str.GetBuffer();
	Srod::PipeVideo::VideoRecord inObj;
	Srod::PipeVideo::VideoRecordList outObjs;
	pbjson::json2pb(StringHelper::GBToUTF8(strJson).c_str(), &inObj);

    m_record = inObj;
	m_rate = 1000;
    m_slider.SetRange(0, 100);
    int ret = PV::Instance()->StartPlayback(m_record, (unsigned long)m_stVideo.GetSafeHwnd());
	if (ret != Srod::Error::SORD_ERR_SUCCESS)
	{
		string strError = "ErrorCode:" + std::to_string(ret);
		MessageBox(strError.c_str());
	}
}


void CPipeVideoDemoDlg::OnBnClickedButtonPlay()
{
    // TODO: 在此添加控件通知处理程序代码
    Srod::Playback::PlaybackCtrlParam param;
    param.set_type(Srod::Playback::PLAYBACK_CTRL_TYPE::RESUME);
    int ret = PV::Instance()->PlaybackCtrl(param);
}


void CPipeVideoDemoDlg::OnBnClickedButtonPause()
{
    // TODO: 在此添加控件通知处理程序代码
    Srod::Playback::PlaybackCtrlParam param;
    param.set_type(Srod::Playback::PLAYBACK_CTRL_TYPE::PAUSE);
	int ret = PV::Instance()->PlaybackCtrl(param);
}

void CPipeVideoDemoDlg::OnBnClickedButtonStop()
{
    // TODO: 在此添加控件通知处理程序代码
	int ret = PV::Instance()->StopPlayback();
    Srod::Playback::PlaybackStatus playbackStatus;
    UpdatePlaybackUI(playbackStatus);
}


void CPipeVideoDemoDlg::OnBnClickedButtonSlower()
{
    // TODO: 在此添加控件通知处理程序代码
    Srod::Playback::PlaybackCtrlParam param;
    param.set_type(Srod::Playback::PLAYBACK_CTRL_TYPE::SET_RATE);
    m_rate = max(125, m_rate / 2);
    param.set_param(m_rate);
	int ret = PV::Instance()->PlaybackCtrl(param);
}


void CPipeVideoDemoDlg::OnBnClickedButtonFaster()
{
    // TODO: 在此添加控件通知处理程序代码
    Srod::Playback::PlaybackCtrlParam param;
    param.set_type(Srod::Playback::PLAYBACK_CTRL_TYPE::SET_RATE);
	m_rate = min(8000, m_rate * 2);
    param.set_param(m_rate);
	int ret = PV::Instance()->PlaybackCtrl(param);
}


void CPipeVideoDemoDlg::OnBnClickedButtonSnapshot()
{
    // TODO: 在此添加控件通知处理程序代码
    Srod::PipeVideo::Image image;
	int ret = PV::Instance()->PlaybackSnapshot(image);
}

void CPipeVideoDemoDlg::OnNMReleasedcaptureSlider(NMHDR* pNMHDR, LRESULT* pResult)
{
	// TODO: 在此添加控件通知处理程序代码
	int pos = m_slider.GetPos();
	Srod::Playback::PlaybackCtrlParam param;
	param.set_type(Srod::Playback::PLAYBACK_CTRL_TYPE::SET_POSITION);
	param.set_param(pos);
	int ret = PV::Instance()->PlaybackCtrl(param);
	*pResult = 0;
}

LRESULT CPipeVideoDemoDlg::OnPlaybackEnd(WPARAM, LPARAM)
{
	OnBnClickedButtonStop();
	return 0;
}

void CPipeVideoDemoDlg::OnCB(int handle, int type, int error, void* pInParam, int inLength, void* pOutParam, int* outLength)
{
    Srod::Playback::PlaybackStatus playbackStatus;
	Srod::Device::CableCarAttribute cableCarAttribute;
	Srod::Device::CableCarStatus cableCarStatus;
	Srod::Device::CarAttribute carAttribute;
	Srod::Device::CarStatus carStatus;
	Srod::Device::PtzAttribute ptzAttribute;
	Srod::Device::PtzStatus ptzStatus;
    switch (type)
    {
	case Srod::CallBackType::CB_CABLE_CAR_ATTRIBUTE:
		PV::Instance()->GetCableCarAttribute(cableCarAttribute);
		UpdateCableCarAttributeUI(cableCarAttribute);
		break;
	case Srod::CallBackType::CB_CABLE_CAR_STATUS:
		PV::Instance()->GetCableCarStatus(cableCarStatus);
		UpdateCableCarStatusUI(cableCarStatus);
		break;
	case Srod::CallBackType::CB_CAR_ATTRIBUTE:
		PV::Instance()->GetCarAttribute(carAttribute);
		UpdateCarAttributeUI(carAttribute);
		break;
	case Srod::CallBackType::CB_CAR_STATUS:
		PV::Instance()->GetCarStatus(carStatus);
		UpdateCarStatusUI(carStatus);
		break;
	case Srod::CallBackType::CB_PTZ_ATTRIBUTE:
		PV::Instance()->GetPtzAttribute(ptzAttribute);
		UpdatePtzAttributeUI(ptzAttribute);
		break;
	case Srod::CallBackType::CB_PTZ_STATUS:
		PV::Instance()->GetPtzStatus(ptzStatus);
		UpdatePtzStatusUI(ptzStatus);
		break;
	case Srod::CallBackType::CB_PLAYBACK_STATUS:
		PV::Instance()->GetPlaybackStatus(playbackStatus);
        UpdatePlaybackUI(playbackStatus);
		break;
	case Srod::CallBackType::CB_PLAYBACK_END:
		PostMessage(WM_PLAYBACK_END, 0, 0);
		break;
    default:
        break;
    }
}

void CPipeVideoDemoDlg::UpdatePlaybackUI(Srod::Playback::PlaybackStatus& playbackStatus)
{
	char szText[32] = { 0 };
	m_slider.SetPos((int)(playbackStatus.position() * 100));
	sprintf(szText, "%02d:%02d:%02d/%02d:%02d:%02d",
		playbackStatus.play_time() / 1000 / 3600,
		playbackStatus.play_time() / 1000 % 3600 / 60,
		playbackStatus.play_time() / 1000 % 60,
		playbackStatus.length() / 1000 / 3600,
		playbackStatus.length() / 1000 % 3600 / 60,
		playbackStatus.length() / 1000 % 60
	);
	m_stPlayTime.SetWindowText(szText);

	strcpy(szText, "1X");
	if (playbackStatus.rate() >= 1000)
		sprintf(szText, "%dX", playbackStatus.rate() / 1000);
	else if (playbackStatus.rate() > 0)
		sprintf(szText, "1/%dX", 1000 / playbackStatus.rate());
	m_stRate.SetWindowText(szText);
}

void CPipeVideoDemoDlg::UpdateCableCarAttributeUI(Srod::Device::CableCarAttribute& cableCarAttribute)
{
	string strJson;
	pbjson::pb2json(&cableCarAttribute, strJson);
	m_edtCableCarAttribute.SetWindowText(strJson.c_str());
}

void CPipeVideoDemoDlg::UpdateCableCarStatusUI(Srod::Device::CableCarStatus& cableCarStatus)
{
	string strJson;
	pbjson::pb2json(&cableCarStatus, strJson);
	m_edtCableCarStatus.SetWindowText(strJson.c_str());
}

void CPipeVideoDemoDlg::UpdateCarAttributeUI(Srod::Device::CarAttribute& carAttribute)
{
	string strJson;
	pbjson::pb2json(&carAttribute, strJson);
	m_edtCarAttribute.SetWindowText(strJson.c_str());
}

void CPipeVideoDemoDlg::UpdateCarStatusUI(Srod::Device::CarStatus& carStatus)
{
	string strJson;
	pbjson::pb2json(&carStatus, strJson);
	m_edtCarStatus.SetWindowText(strJson.c_str());
}

void CPipeVideoDemoDlg::UpdatePtzAttributeUI(Srod::Device::PtzAttribute& ptzAttribute)
{
	string strJson;
	pbjson::pb2json(&ptzAttribute, strJson);
	m_edtPtzAttribute.SetWindowText(strJson.c_str());
}

void CPipeVideoDemoDlg::UpdatePtzStatusUI(Srod::Device::PtzStatus& ptzStatus)
{
	string strJson;
	pbjson::pb2json(&ptzStatus, strJson);
	m_edtPtzStatus.SetWindowText(strJson.c_str());
}

void CPipeVideoDemoDlg::OnBnClickedButtonLogin()
{
    // TODO: 在此添加控件通知处理程序代码
    CString strUserName;
    CString strPassword;
	m_edtUserName.GetWindowText(strUserName);
	m_edtPassword.GetWindowText(strPassword);
	int ret = PV::Instance()->Login(strUserName.GetBuffer(), strUserName.GetBuffer());
	Srod::PipeVideo::User user;
	ret = PV::Instance()->GetCurrentUser(user);
	m_edtUserName.SetWindowText(user.username().c_str());
	m_edtPassword.SetWindowText(user.password().c_str());
}


void CPipeVideoDemoDlg::OnBnClickedButtonLogout()
{
    // TODO: 在此添加控件通知处理程序代码
	int ret = PV::Instance()->Logout();
}


void CPipeVideoDemoDlg::OnBnClickedButtonGetUserList()
{
    // TODO: 在此添加控件通知处理程序代码
	Srod::PipeVideo::User inObj;
	Srod::PipeVideo::UserList outObjs;
    int ret = PV::Instance()->UserOperation(Srod::PipeVideo::RESOURCE_OPERATION_TYPE::RESOURCE_OP_QUERY, inObj, outObjs);
	if (ret != Srod::Error::SORD_ERR_SUCCESS)
	{
		string strError = "ErrorCode:" + std::to_string(ret);
		MessageBox(strError.c_str());
		return;
	}
	string strJson;
	pbjson::pb2json(&outObjs, strJson);
    m_edtOutputParam.SetWindowText(StringHelper::UTF8ToGB(strJson).c_str());
}


void CPipeVideoDemoDlg::OnBnClickedButtonGenMachineCode()
{
    // TODO: 在此添加控件通知处理程序代码
    string strMachineCode;
    int ret = PV::Instance()->GenerateMachineCode(strMachineCode);
    if (ret != Srod::Error::SORD_ERR_SUCCESS)
    {
        string strError = "ErrorCode:" + std::to_string(ret);
		MessageBox(strError.c_str());
        return;
    }
	m_edtOutputParam.SetWindowText(strMachineCode.c_str());
}


void CPipeVideoDemoDlg::OnBnClickedButtonRegister()
{
    // TODO: 在此添加控件通知处理程序代码
	string strRegisterCode;
    Srod::License::LicenseInfo licenseInfo;
    CString str;
    m_edtInputParam.GetWindowText(str);
    if (str.IsEmpty())
	{
		CString strError;
		strError.LoadString(IDS_INPUT_PARAM_MUST_NOT_BE_NULL);
		MessageBox(strError);
		return;
	}
	strRegisterCode = str.GetBuffer();
	int ret = PV::Instance()->Register(strRegisterCode, licenseInfo);
	if (ret != Srod::Error::SORD_ERR_SUCCESS)
	{
		string strError = "ErrorCode:" + std::to_string(ret);
		MessageBox(strError.c_str());
        return;
	}
	string strJson;
	pbjson::pb2json(&licenseInfo, strJson);
	m_edtOutputParam.SetWindowText(strJson.c_str());
}


void CPipeVideoDemoDlg::OnBnClickedButtonGetRecordList()
{
    // TODO: 在此添加控件通知处理程序代码
	Srod::PipeVideo::VideoRecord inObj;
	Srod::PipeVideo::VideoRecordList outObjs;
	int ret = PV::Instance()->VideoRecordOperation(Srod::PipeVideo::RESOURCE_OPERATION_TYPE::RESOURCE_OP_QUERY, inObj, outObjs);
	if (ret != Srod::Error::SORD_ERR_SUCCESS)
	{
		string strError = "ErrorCode:" + std::to_string(ret);
		MessageBox(strError.c_str());
		return;
	}
	string strJson;
	pbjson::pb2json(&outObjs, strJson);
	m_edtOutputParam.SetWindowText(StringHelper::UTF8ToGB(strJson).c_str());
}


void CPipeVideoDemoDlg::OnBnClickedButtonCreateRecord()
{
    // TODO: 在此添加控件通知处理程序代码
	CString str;
	m_edtInputParam.GetWindowText(str);
	if (str.IsEmpty())
	{
		CString strError;
		strError.LoadString(IDS_INPUT_PARAM_MUST_NOT_BE_NULL);
		MessageBox(strError);
		return;
	}
	string strJson = str.GetBuffer();
	Srod::PipeVideo::VideoRecord inObj; 
	Srod::PipeVideo::VideoRecordList outObjs;
	pbjson::json2pb(StringHelper::GBToUTF8(strJson).c_str(), &inObj);
	int ret = PV::Instance()->VideoRecordOperation(Srod::PipeVideo::RESOURCE_OPERATION_TYPE::RESOURCE_OP_CREATE, inObj, outObjs);
	if (ret != Srod::Error::SORD_ERR_SUCCESS)
	{
		string strError = "ErrorCode:" + std::to_string(ret);
		MessageBox(strError.c_str());
		return;
	}
}


void CPipeVideoDemoDlg::OnBnClickedButtonDeleteRecord()
{
    // TODO: 在此添加控件通知处理程序代码
	CString str;
	m_edtInputParam.GetWindowText(str);
	if (str.IsEmpty())
	{
		CString strError;
		strError.LoadString(IDS_INPUT_PARAM_MUST_NOT_BE_NULL);
		MessageBox(strError);
		return;
	}
	string strJson = str.GetBuffer();
	Srod::PipeVideo::VideoRecord inObj;
	Srod::PipeVideo::VideoRecordList outObjs;
	pbjson::json2pb(StringHelper::GBToUTF8(strJson).c_str(), &inObj);
	int ret = PV::Instance()->VideoRecordOperation(Srod::PipeVideo::RESOURCE_OPERATION_TYPE::RESOURCE_OP_DELETE, inObj, outObjs);
	if (ret != Srod::Error::SORD_ERR_SUCCESS)
	{
		string strError = "ErrorCode:" + std::to_string(ret);
		MessageBox(strError.c_str());
		return;
	}
}


void CPipeVideoDemoDlg::OnBnClickedButtonGetImageList()
{
    // TODO: 在此添加控件通知处理程序代码
	Srod::PipeVideo::Image inObj;
	Srod::PipeVideo::ImageList outObjs;
	int ret = PV::Instance()->ImageOperation(Srod::PipeVideo::RESOURCE_OPERATION_TYPE::RESOURCE_OP_QUERY, inObj, outObjs);
	if (ret != Srod::Error::SORD_ERR_SUCCESS)
	{
		string strError = "ErrorCode:" + std::to_string(ret);
		MessageBox(strError.c_str());
		return;
	}
	string strJson;
	pbjson::pb2json(&outObjs, strJson);
	m_edtOutputParam.SetWindowText(StringHelper::UTF8ToGB(strJson).c_str());
}


void CPipeVideoDemoDlg::OnBnClickedButtonCreateImage()
{
    // TODO: 在此添加控件通知处理程序代码
	CString str;
	m_edtInputParam.GetWindowText(str);
	if (str.IsEmpty())
	{
		CString strError;
		strError.LoadString(IDS_INPUT_PARAM_MUST_NOT_BE_NULL);
		MessageBox(strError);
		return;
	}
	string strJson = str.GetBuffer();
	Srod::PipeVideo::Image inObj;
	Srod::PipeVideo::ImageList outObjs;
	pbjson::json2pb(StringHelper::GBToUTF8(strJson).c_str(), &inObj);
	int ret = PV::Instance()->ImageOperation(Srod::PipeVideo::RESOURCE_OPERATION_TYPE::RESOURCE_OP_CREATE, inObj, outObjs);
	if (ret != Srod::Error::SORD_ERR_SUCCESS)
	{
		string strError = "ErrorCode:" + std::to_string(ret);
		MessageBox(strError.c_str());
		return;
	}
}


void CPipeVideoDemoDlg::OnBnClickedButtonDeleteImage()
{
    // TODO: 在此添加控件通知处理程序代码
	CString str;
	m_edtInputParam.GetWindowText(str);
	if (str.IsEmpty())
	{
		CString strError;
		strError.LoadString(IDS_INPUT_PARAM_MUST_NOT_BE_NULL);
		MessageBox(strError);
		return;
	}
	string strJson = str.GetBuffer();
	Srod::PipeVideo::Image inObj;
	Srod::PipeVideo::ImageList outObjs;
	pbjson::json2pb(StringHelper::GBToUTF8(strJson).c_str(), &inObj);
	int ret = PV::Instance()->ImageOperation(Srod::PipeVideo::RESOURCE_OPERATION_TYPE::RESOURCE_OP_DELETE, inObj, outObjs);
	if (ret != Srod::Error::SORD_ERR_SUCCESS)
	{
		string strError = "ErrorCode:" + std::to_string(ret);
		MessageBox(strError.c_str());
		return;
	}
}


void CPipeVideoDemoDlg::OnBnClickedButtonGetBugList()
{
	// TODO: 在此添加控件通知处理程序代码
	Srod::PipeVideo::Bug inObj;
	Srod::PipeVideo::BugList outObjs;
	int ret = PV::Instance()->BugOperation(Srod::PipeVideo::RESOURCE_OPERATION_TYPE::RESOURCE_OP_QUERY, inObj, outObjs);
	if (ret != Srod::Error::SORD_ERR_SUCCESS)
	{
		string strError = "ErrorCode:" + std::to_string(ret);
		MessageBox(strError.c_str());
		return;
	}
	string strJson;
	pbjson::pb2json(&outObjs, strJson);
	m_edtOutputParam.SetWindowText(StringHelper::UTF8ToGB(strJson).c_str());
}


void CPipeVideoDemoDlg::OnBnClickedButtonCreateBug()
{
	// TODO: 在此添加控件通知处理程序代码
	CString str;
	m_edtInputParam.GetWindowText(str);
	if (str.IsEmpty())
	{
		CString strError;
		strError.LoadString(IDS_INPUT_PARAM_MUST_NOT_BE_NULL);
		MessageBox(strError);
		return;
	}
	string strJson = str.GetBuffer();
	Srod::PipeVideo::Bug inObj;
	Srod::PipeVideo::BugList outObjs;
	pbjson::json2pb(StringHelper::GBToUTF8(strJson).c_str(), &inObj);
	int ret = PV::Instance()->BugOperation(Srod::PipeVideo::RESOURCE_OPERATION_TYPE::RESOURCE_OP_CREATE, inObj, outObjs);
	if (ret != Srod::Error::SORD_ERR_SUCCESS)
	{
		string strError = "ErrorCode:" + std::to_string(ret);
		MessageBox(strError.c_str());
		return;
	}
}


void CPipeVideoDemoDlg::OnBnClickedButtonDeleteBug()
{
	// TODO: 在此添加控件通知处理程序代码
	CString str;
	m_edtInputParam.GetWindowText(str);
	if (str.IsEmpty())
	{
		CString strError;
		strError.LoadString(IDS_INPUT_PARAM_MUST_NOT_BE_NULL);
		MessageBox(strError);
		return;
	}
	string strJson = str.GetBuffer();
	Srod::PipeVideo::Bug inObj;
	Srod::PipeVideo::BugList outObjs;
	pbjson::json2pb(StringHelper::GBToUTF8(strJson).c_str(), &inObj);
	int ret = PV::Instance()->BugOperation(Srod::PipeVideo::RESOURCE_OPERATION_TYPE::RESOURCE_OP_DELETE, inObj, outObjs);
	if (ret != Srod::Error::SORD_ERR_SUCCESS)
	{
		string strError = "ErrorCode:" + std::to_string(ret);
		MessageBox(strError.c_str());
		return;
	}
}


void CPipeVideoDemoDlg::OnBnClickedButtonUpdateBug()
{
	// TODO: 在此添加控件通知处理程序代码
	CString str;
	m_edtInputParam.GetWindowText(str);
	if (str.IsEmpty())
	{
		CString strError;
		strError.LoadString(IDS_INPUT_PARAM_MUST_NOT_BE_NULL);
		MessageBox(strError);
		return;
	}
	string strJson = str.GetBuffer();
	Srod::PipeVideo::Bug inObj;
	Srod::PipeVideo::BugList outObjs;
	pbjson::json2pb(StringHelper::GBToUTF8(strJson).c_str(), &inObj);
	int ret = PV::Instance()->BugOperation(Srod::PipeVideo::RESOURCE_OPERATION_TYPE::RESOURCE_OP_UPDATE, inObj, outObjs);
	if (ret != Srod::Error::SORD_ERR_SUCCESS)
	{
		string strError = "ErrorCode:" + std::to_string(ret);
		MessageBox(strError.c_str());
		return;
	}
}


void CPipeVideoDemoDlg::OnBnClickedButtonGetTitleList()
{
	// TODO: 在此添加控件通知处理程序代码
	Srod::PipeVideo::Title inObj;
	Srod::PipeVideo::TitleList outObjs;
	int ret = PV::Instance()->TitleOperation(Srod::PipeVideo::RESOURCE_OPERATION_TYPE::RESOURCE_OP_QUERY, inObj, outObjs);
	if (ret != Srod::Error::SORD_ERR_SUCCESS)
	{
		string strError = "ErrorCode:" + std::to_string(ret);
		MessageBox(strError.c_str());
		return;
	}
	string strJson;
	pbjson::pb2json(&outObjs, strJson);
	m_edtOutputParam.SetWindowText(StringHelper::UTF8ToGB(strJson).c_str());
}


void CPipeVideoDemoDlg::OnBnClickedButtonCreateTitle()
{
	// TODO: 在此添加控件通知处理程序代码
	CString str;
	m_edtInputParam.GetWindowText(str);
	if (str.IsEmpty())
	{
		CString strError;
		strError.LoadString(IDS_INPUT_PARAM_MUST_NOT_BE_NULL);
		MessageBox(strError);
		return;
	}
	string strJson = str.GetBuffer();
	Srod::PipeVideo::Title inObj;
	Srod::PipeVideo::TitleList outObjs;
	pbjson::json2pb(StringHelper::GBToUTF8(strJson).c_str(), &inObj);
	int ret = PV::Instance()->TitleOperation(Srod::PipeVideo::RESOURCE_OPERATION_TYPE::RESOURCE_OP_CREATE, inObj, outObjs);
	if (ret != Srod::Error::SORD_ERR_SUCCESS)
	{
		string strError = "ErrorCode:" + std::to_string(ret);
		MessageBox(strError.c_str());
		return;
	}
}


void CPipeVideoDemoDlg::OnBnClickedButtonDeleteTitle()
{
	// TODO: 在此添加控件通知处理程序代码
	CString str;
	m_edtInputParam.GetWindowText(str);
	if (str.IsEmpty())
	{
		CString strError;
		strError.LoadString(IDS_INPUT_PARAM_MUST_NOT_BE_NULL);
		MessageBox(strError);
		return;
	}
	string strJson = str.GetBuffer();
	Srod::PipeVideo::Title inObj;
	Srod::PipeVideo::TitleList outObjs;
	pbjson::json2pb(StringHelper::GBToUTF8(strJson).c_str(), &inObj);
	int ret = PV::Instance()->TitleOperation(Srod::PipeVideo::RESOURCE_OPERATION_TYPE::RESOURCE_OP_DELETE, inObj, outObjs);
	if (ret != Srod::Error::SORD_ERR_SUCCESS)
	{
		string strError = "ErrorCode:" + std::to_string(ret);
		MessageBox(strError.c_str());
		return;
	}
}


void CPipeVideoDemoDlg::OnBnClickedButtonUpdateTitle()
{
	// TODO: 在此添加控件通知处理程序代码
	CString str;
	m_edtInputParam.GetWindowText(str);
	if (str.IsEmpty())
	{
		CString strError;
		strError.LoadString(IDS_INPUT_PARAM_MUST_NOT_BE_NULL);
		MessageBox(strError);
		return;
	}
	string strJson = str.GetBuffer();
	Srod::PipeVideo::Title inObj;
	Srod::PipeVideo::TitleList outObjs;
	pbjson::json2pb(StringHelper::GBToUTF8(strJson).c_str(), &inObj);
	int ret = PV::Instance()->TitleOperation(Srod::PipeVideo::RESOURCE_OPERATION_TYPE::RESOURCE_OP_UPDATE, inObj, outObjs);
	if (ret != Srod::Error::SORD_ERR_SUCCESS)
	{
		string strError = "ErrorCode:" + std::to_string(ret);
		MessageBox(strError.c_str());
		return;
	}
}


void CPipeVideoDemoDlg::OnBnClickedButtonGetVideoOsdList()
{
	// TODO: 在此添加控件通知处理程序代码
	Srod::PipeVideo::VideoOSD inObj;
	Srod::PipeVideo::VideoOSDList outObjs;
	int ret = PV::Instance()->VideoOsdOperation(Srod::PipeVideo::RESOURCE_OPERATION_TYPE::RESOURCE_OP_QUERY, inObj, outObjs);
	if (ret != Srod::Error::SORD_ERR_SUCCESS)
	{
		string strError = "ErrorCode:" + std::to_string(ret);
		MessageBox(strError.c_str());
		return;
	}
	string strJson;
	pbjson::pb2json(&outObjs, strJson);
	m_edtOutputParam.SetWindowText(StringHelper::UTF8ToGB(strJson).c_str());
}


void CPipeVideoDemoDlg::OnBnClickedButtonCreateVideoOsd()
{
	// TODO: 在此添加控件通知处理程序代码
	CString str;
	m_edtInputParam.GetWindowText(str);
	if (str.IsEmpty())
	{
		CString strError;
		strError.LoadString(IDS_INPUT_PARAM_MUST_NOT_BE_NULL);
		MessageBox(strError);
		return;
	}
	string strJson = str.GetBuffer();
	Srod::PipeVideo::VideoOSD inObj;
	Srod::PipeVideo::VideoOSDList outObjs;
	pbjson::json2pb(StringHelper::GBToUTF8(strJson).c_str(), &inObj);
	int ret = PV::Instance()->VideoOsdOperation(Srod::PipeVideo::RESOURCE_OPERATION_TYPE::RESOURCE_OP_CREATE, inObj, outObjs);
	if (ret != Srod::Error::SORD_ERR_SUCCESS)
	{
		string strError = "ErrorCode:" + std::to_string(ret);
		MessageBox(strError.c_str());
		return;
	}
}


void CPipeVideoDemoDlg::OnBnClickedButtonDeleteVideoOsd()
{
	// TODO: 在此添加控件通知处理程序代码
	CString str;
	m_edtInputParam.GetWindowText(str);
	if (str.IsEmpty())
	{
		CString strError;
		strError.LoadString(IDS_INPUT_PARAM_MUST_NOT_BE_NULL);
		MessageBox(strError);
		return;
	}
	string strJson = str.GetBuffer();
	Srod::PipeVideo::VideoOSD inObj;
	Srod::PipeVideo::VideoOSDList outObjs;
	pbjson::json2pb(StringHelper::GBToUTF8(strJson).c_str(), &inObj);
	int ret = PV::Instance()->VideoOsdOperation(Srod::PipeVideo::RESOURCE_OPERATION_TYPE::RESOURCE_OP_DELETE, inObj, outObjs);
	if (ret != Srod::Error::SORD_ERR_SUCCESS)
	{
		string strError = "ErrorCode:" + std::to_string(ret);
		MessageBox(strError.c_str());
		return;
	}
}


void CPipeVideoDemoDlg::OnBnClickedButtonUpdateVideoOsd()
{
	// TODO: 在此添加控件通知处理程序代码
	CString str;
	m_edtInputParam.GetWindowText(str);
	if (str.IsEmpty())
	{
		CString strError;
		strError.LoadString(IDS_INPUT_PARAM_MUST_NOT_BE_NULL);
		MessageBox(strError);
		return;
	}
	string strJson = str.GetBuffer();
	Srod::PipeVideo::VideoOSD inObj;
	Srod::PipeVideo::VideoOSDList outObjs;
	pbjson::json2pb(StringHelper::GBToUTF8(strJson).c_str(), &inObj);
	int ret = PV::Instance()->VideoOsdOperation(Srod::PipeVideo::RESOURCE_OPERATION_TYPE::RESOURCE_OP_UPDATE, inObj, outObjs);
	if (ret != Srod::Error::SORD_ERR_SUCCESS)
	{
		string strError = "ErrorCode:" + std::to_string(ret);
		MessageBox(strError.c_str());
		return;
	}
}


void CPipeVideoDemoDlg::OnBnClickedButtonLoadConfig()
{
	// TODO: 在此添加控件通知处理程序代码
	Srod::PipeVideo::PVConfig config;
	int ret = PV::Instance()->LoadConfig(config);
	if (ret != Srod::Error::SORD_ERR_SUCCESS)
	{
		string strError = "ErrorCode:" + std::to_string(ret);
		MessageBox(strError.c_str());
		return;
	}
	string strJson;
	pbjson::pb2json(&config, strJson);
	m_edtOutputParam.SetWindowText(StringHelper::UTF8ToGB(strJson).c_str());
}


void CPipeVideoDemoDlg::OnBnClickedButtonSaveConfig()
{
	// TODO: 在此添加控件通知处理程序代码
	CString str;
	m_edtInputParam.GetWindowText(str);
	if (str.IsEmpty())
	{
		CString strError;
		strError.LoadString(IDS_INPUT_PARAM_MUST_NOT_BE_NULL);
		MessageBox(strError);
		return;
	}
	string strJson = str.GetBuffer();
	Srod::PipeVideo::PVConfig config;
	pbjson::json2pb(StringHelper::GBToUTF8(strJson).c_str(), &config);
	int ret = PV::Instance()->SaveConfig(config);
	if (ret != Srod::Error::SORD_ERR_SUCCESS)
	{
		string strError = "ErrorCode:" + std::to_string(ret);
		MessageBox(strError.c_str());
		return;
	}
}


void CPipeVideoDemoDlg::OnBnClickedButtonOpenDevice()
{
	// TODO: 在此添加控件通知处理程序代码
	int ret = PV::Instance()->OpenDevice();
}


void CPipeVideoDemoDlg::OnBnClickedButtonCloseDevice()
{
	// TODO: 在此添加控件通知处理程序代码
	int ret = PV::Instance()->CloseDevice();
}


void CPipeVideoDemoDlg::OnBnClickedButtonStartLive()
{
	// TODO: 在此添加控件通知处理程序代码
	int ret = PV::Instance()->StartLivePlay((unsigned long)m_stLiveVideo.GetSafeHwnd());
}


void CPipeVideoDemoDlg::OnBnClickedButtonStopLive()
{
	// TODO: 在此添加控件通知处理程序代码
	int ret = PV::Instance()->StopLivePlay();
}


void CPipeVideoDemoDlg::OnBnClickedButtonStartRecord()
{
	// TODO: 在此添加控件通知处理程序代码
	Srod::PipeVideo::VideoRecord record;
	int ret = PV::Instance()->StartRecord(record);
}


void CPipeVideoDemoDlg::OnBnClickedButtonStopRecord()
{
	// TODO: 在此添加控件通知处理程序代码
	int ret = PV::Instance()->StopRecord();
}


void CPipeVideoDemoDlg::OnBnClickedButtonPauseRecord()
{
	// TODO: 在此添加控件通知处理程序代码
	int ret = PV::Instance()->PauseRecord(true);
}


void CPipeVideoDemoDlg::OnBnClickedButtonResumeRecord()
{
	// TODO: 在此添加控件通知处理程序代码
	int ret = PV::Instance()->PauseRecord(false);
}


void CPipeVideoDemoDlg::OnBnClickedButtonLiveSnapshot()
{
	// TODO: 在此添加控件通知处理程序代码
	Srod::PipeVideo::Image image;
	int ret = PV::Instance()->LiveSnapshot(image);
}

