
// LicenseToolDlg.h: 头文件
//

#pragma once
#include <string>

using namespace std;

// CLicenseToolDlg 对话框
class CLicenseToolDlg : public CDialogEx
{
// 构造
public:
	CLicenseToolDlg(CWnd* pParent = nullptr);	// 标准构造函数

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_LICENSETOOL_DIALOG };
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
	afx_msg void OnBnClickedButtonGenRegisterCode();
	afx_msg void OnBnClickedButtonSaveRegisterCode();
private:
	CEdit m_edtMachineCode;
	int m_licensedDays;
	CEdit m_edtRegisterCode;
	string m_strMachineCode;
	string m_strRegisterCode;
	void SaveRegisterCodeToFile(string fileName, string registerCode);
	void LoadMachineCodeFromFile(string fileName, string& machineCode);
public:
	afx_msg void OnBnClickedButtonOpenMachineCode();
};
