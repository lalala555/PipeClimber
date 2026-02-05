
// LicenseToolDlg.cpp: 实现文件
//

#include "pch.h"
#include "framework.h"
#include "LicenseTool.h"
#include "LicenseToolDlg.h"
#include "afxdialogex.h"

#include "./../include/SrodLicenseApi.h"
#include "./../common/protocpp/SrodLicenseDefine.pb.h"
#include "./../common/protocpp/SrodError.pb.h"
#include <afxstr.h>

#ifdef _DEBUG
    #define new DEBUG_NEW
#endif

#define MAX_BUF_SIZE 10240


int CALLBACK LicenseCallback(
    void* pUser,
    int type,
    int error,
    void* pInParam,
    int inLength,
    void* pOutParam,
    int* outLength
    )
{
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


// CLicenseToolDlg 对话框



CLicenseToolDlg::CLicenseToolDlg(CWnd* pParent /*=nullptr*/)
    : CDialogEx(IDD_LICENSETOOL_DIALOG, pParent)
    , m_licensedDays(-1)
{
    m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CLicenseToolDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_EDIT_MACHINE_CODE, m_edtMachineCode);
    DDX_Text(pDX, IDC_EDIT_LICENSED_DAYS, m_licensedDays);
    DDV_MinMaxInt(pDX, m_licensedDays, -1, 65535);
    DDX_Control(pDX, IDC_EDIT_REGISTER_CODE, m_edtRegisterCode);
}

BEGIN_MESSAGE_MAP(CLicenseToolDlg, CDialogEx)
    ON_WM_SYSCOMMAND()
    ON_WM_PAINT()
    ON_WM_QUERYDRAGICON()
    ON_BN_CLICKED(IDC_BUTTON_GEN_REGISTER_CODE, &CLicenseToolDlg::OnBnClickedButtonGenRegisterCode)
    ON_BN_CLICKED(IDC_BUTTON_SAVE_REGISTER_CODE, &CLicenseToolDlg::OnBnClickedButtonSaveRegisterCode)
    ON_BN_CLICKED(IDC_BUTTON_OPEN_MACHINE_CODE, &CLicenseToolDlg::OnBnClickedButtonOpenMachineCode)
END_MESSAGE_MAP()


// CLicenseToolDlg 消息处理程序

BOOL CLicenseToolDlg::OnInitDialog()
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

    SROD_License_Init();

    return TRUE;  // 除非将焦点设置到控件，否则返回 TRUE
}

void CLicenseToolDlg::OnSysCommand(UINT nID, LPARAM lParam)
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

void CLicenseToolDlg::OnPaint()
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
HCURSOR CLicenseToolDlg::OnQueryDragIcon()
{
    return static_cast<HCURSOR>(m_hIcon);
}



void CLicenseToolDlg::OnBnClickedButtonGenRegisterCode()
{
    // TODO: 在此添加控件通知处理程序代码

    UpdateData();

    Srod::License::LicenseData license;
    license.set_licensed_days(m_licensedDays);
    int size = license.ByteSizeLong();
    char* pBuf = new char[size];
    license.SerializeToArray(pBuf, size);

	char* pRegisterCode = new char[MAX_BUF_SIZE];
	char* pMachineCode = new char[MAX_BUF_SIZE];
    int outLength = MAX_BUF_SIZE;
    m_edtMachineCode.GetWindowText(pMachineCode, MAX_BUF_SIZE);
    m_strMachineCode = pMachineCode;

    int ok = SROD_License_GenerateRegisterCode(pBuf, size, (char*)m_strMachineCode.c_str(), pRegisterCode, &outLength);
    if (ok == Srod::Error::SORD_ERR_SUCCESS)
    {
		m_strRegisterCode = pRegisterCode;
		m_edtRegisterCode.SetWindowText(pRegisterCode);
    }
    else
    {
        m_strRegisterCode.clear();
        CString strErr;
        BOOL ok = strErr.LoadString(IDS_ERR_INVALID_MACHINE_CODE);
		m_edtRegisterCode.SetWindowText(strErr);
    }

    delete[]pBuf;
    delete[]pRegisterCode;
    delete[]pMachineCode;
}


void CLicenseToolDlg::OnBnClickedButtonSaveRegisterCode()
{
    // TODO: 在此添加控件通知处理程序代码
    if (m_strRegisterCode.length() == 0)
    {
		CString strErr;
		BOOL ok = strErr.LoadString(IDS_ERR_INVALID_MACHINE_CODE);
		MessageBox(strErr);
        return;
    }
    CString strFile;
    CString defFile;
    CTime t = CTime::GetCurrentTime();
    defFile.Format("license_%s.txt", t.Format("%Y%m%d-%H%M%S").GetBuffer());
    CFileDialog dlg(FALSE, "Text File(*.txt)|*.txt", defFile, OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, "Text File(*.txt)|*.txt||");
    int ok = dlg.DoModal();
    if (ok == 1)
    {
        strFile = dlg.GetPathName();
        SaveRegisterCodeToFile(string(strFile), m_strRegisterCode);
    }
}

void CLicenseToolDlg::SaveRegisterCodeToFile(string fileName, string registerCode)
{
    CFile file(fileName.c_str(), CFile::modeCreate | CFile::modeWrite);
    file.Write(registerCode.c_str(), registerCode.length());
    file.Close();
}

void CLicenseToolDlg::OnBnClickedButtonOpenMachineCode()
{
    // TODO: 在此添加控件通知处理程序代码
	CString strFile;
	CFileDialog dlg(TRUE, "Text File(*.txt)|*.txt", "", OFN_HIDEREADONLY, "Text File(*.txt)|*.txt||");
	int ok = dlg.DoModal();
	if (ok == 1)
	{
		strFile = dlg.GetPathName();
        string machineCode;
		LoadMachineCodeFromFile(string(strFile), machineCode);
        if (machineCode.empty())
        {
			CString strErr;
			BOOL ok = strErr.LoadString(IDS_ERR_INVALID_MACHINE_CODE);
			MessageBox(strErr);
			return;
        }
        m_strMachineCode = machineCode;
		m_edtMachineCode.SetWindowText((LPCTSTR)m_strMachineCode.c_str());
	}
}

void CLicenseToolDlg::LoadMachineCodeFromFile(string fileName, string& machineCode)
{
    char buf[MAX_BUF_SIZE] = { 0 };
	CFile file(fileName.c_str(), CFile::modeRead);
    if (file.GetLength() == 0 || file.GetLength() >= MAX_BUF_SIZE)
    {
        return;
    }
	file.Read(buf, MAX_BUF_SIZE);
    machineCode = buf;
	file.Close();
}
