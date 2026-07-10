#pragma once

class CHuashuDlg : public CDialogEx
{
public:
	CHuashuDlg(CWnd* pParent = nullptr);

#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_HUASHU_DIALOG };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual BOOL OnInitDialog();

	DECLARE_MESSAGE_MAP()

public:
	CString m_strHuashu;
	BOOL m_bTopMost;

	afx_msg void OnBnClickedCheckTopmost();
	afx_msg void OnDestroy();
	afx_msg void OnEnChangeEditHuashu();

	static void SetHuashuText(const CString& str);
	static CString GetHuashuText();

private:
	static HHOOK s_hMouseHook;
	static CString s_strHuashu;
	static BOOL s_bRightButtonDown;
	static LRESULT CALLBACK LowLevelMouseProc(int nCode, WPARAM wParam, LPARAM lParam);

	void InstallMouseHook();
	void UninstallMouseHook();
	void CopyTextToClipboard(const CString& str);
	static void SimulatePaste();
};
