#include "stdafx.h"
#include "HuashuApp.h"
#include "HuashuDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

HHOOK CHuashuDlg::s_hMouseHook = NULL;
CString CHuashuDlg::s_strHuashu;
BOOL CHuashuDlg::s_bRightButtonDown = FALSE;

CHuashuDlg::CHuashuDlg(CWnd* pParent)
	: CDialogEx(IDD_HUASHU_DIALOG, pParent)
	, m_strHuashu(_T(""))
	, m_bTopMost(FALSE)
{
}

void CHuashuDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT_HUASHU, m_strHuashu);
	DDX_Check(pDX, IDC_CHECK_TOPMOST, m_bTopMost);
}

BEGIN_MESSAGE_MAP(CHuashuDlg, CDialogEx)
	ON_BN_CLICKED(IDC_CHECK_TOPMOST, &CHuashuDlg::OnBnClickedCheckTopmost)
	ON_WM_DESTROY()
	ON_EN_CHANGE(IDC_EDIT_HUASHU, &CHuashuDlg::OnEnChangeEditHuashu)
END_MESSAGE_MAP()

BOOL CHuashuDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	SetIcon(AfxGetApp()->LoadIcon(IDR_MAINFRAME), TRUE);
	SetIcon(AfxGetApp()->LoadIcon(IDR_MAINFRAME), FALSE);

	InstallMouseHook();

	return TRUE;
}

void CHuashuDlg::OnDestroy()
{
	UninstallMouseHook();
	CDialogEx::OnDestroy();
}

void CHuashuDlg::OnBnClickedCheckTopmost()
{
	UpdateData(TRUE);
	if (m_bTopMost)
	{
		SetWindowPos(&wndTopMost, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);
	}
	else
	{
		SetWindowPos(&wndNoTopMost, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);
	}
}

void CHuashuDlg::SetHuashuText(const CString& str)
{
	s_strHuashu = str;
}

CString CHuashuDlg::GetHuashuText()
{
	return s_strHuashu;
}

void CHuashuDlg::InstallMouseHook()
{
	if (s_hMouseHook == NULL)
	{
		s_hMouseHook = SetWindowsHookEx(WH_MOUSE_LL, LowLevelMouseProc,
			AfxGetInstanceHandle(), 0);
	}
}

void CHuashuDlg::UninstallMouseHook()
{
	if (s_hMouseHook != NULL)
	{
		UnhookWindowsHookEx(s_hMouseHook);
		s_hMouseHook = NULL;
	}
}

LRESULT CALLBACK CHuashuDlg::LowLevelMouseProc(int nCode, WPARAM wParam, LPARAM lParam)
{
	if (nCode >= 0)
	{
		// Track right button state
		if (wParam == WM_RBUTTONDOWN)
		{
			s_bRightButtonDown = TRUE;
		}
		else if (wParam == WM_RBUTTONUP)
		{
			s_bRightButtonDown = FALSE;
		}
		// Check for left click while right button is held
		else if (wParam == WM_LBUTTONDOWN && s_bRightButtonDown)
		{
			CString strText = GetHuashuText();
			if (!strText.IsEmpty())
			{
				// Copy text to clipboard
				if (::OpenClipboard(NULL))
				{
					::EmptyClipboard();

					int nLen = (strText.GetLength() + 1) * sizeof(TCHAR);
					HGLOBAL hMem = GlobalAlloc(GMEM_MOVEABLE, nLen);
					if (hMem)
					{
						LPTSTR pStr = (LPTSTR)GlobalLock(hMem);
						if (pStr)
						{
							_tcscpy_s(pStr, strText.GetLength() + 1, strText);
							GlobalUnlock(hMem);

#ifdef _UNICODE
							::SetClipboardData(CF_UNICODETEXT, hMem);
#else
							::SetClipboardData(CF_TEXT, hMem);
#endif
						}
					}
					::CloseClipboard();
				}

				// Simulate Ctrl+V paste
				SimulatePaste();

				return 1;
			}
		}
	}

	return CallNextHookEx(s_hMouseHook, nCode, wParam, lParam);
}

void CHuashuDlg::SimulatePaste()
{
	INPUT inputs[4] = {};

	// Press Ctrl
	inputs[0].type = INPUT_KEYBOARD;
	inputs[0].ki.wVk = VK_CONTROL;

	// Press V
	inputs[1].type = INPUT_KEYBOARD;
	inputs[1].ki.wVk = 'V';

	// Release V
	inputs[2].type = INPUT_KEYBOARD;
	inputs[2].ki.wVk = 'V';
	inputs[2].ki.dwFlags = KEYEVENTF_KEYUP;

	// Release Ctrl
	inputs[3].type = INPUT_KEYBOARD;
	inputs[3].ki.wVk = VK_CONTROL;
	inputs[3].ki.dwFlags = KEYEVENTF_KEYUP;

	SendInput(4, inputs, sizeof(INPUT));
}

void CHuashuDlg::CopyTextToClipboard(const CString& str)
{
	if (::OpenClipboard(GetSafeHwnd()))
	{
		::EmptyClipboard();

		int nLen = (str.GetLength() + 1) * sizeof(TCHAR);
		HGLOBAL hMem = GlobalAlloc(GMEM_MOVEABLE, nLen);
		if (hMem)
		{
			LPTSTR pStr = (LPTSTR)GlobalLock(hMem);
			if (pStr)
			{
				_tcscpy_s(pStr, str.GetLength() + 1, str);
				GlobalUnlock(hMem);

#ifdef _UNICODE
				::SetClipboardData(CF_UNICODETEXT, hMem);
#else
				::SetClipboardData(CF_TEXT, hMem);
#endif
			}
		}
		::CloseClipboard();
	}
}

void CHuashuDlg::OnEnChangeEditHuashu()
{
	UpdateData(TRUE);
	SetHuashuText(m_strHuashu);
}
