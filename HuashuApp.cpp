#include "stdafx.h"
#include "HuashuApp.h"
#include "HuashuDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

CHuashuApp theApp;

BEGIN_MESSAGE_MAP(CHuashuApp, CWinApp)
END_MESSAGE_MAP()

CHuashuApp::CHuashuApp()
{
}

BOOL CHuashuApp::InitInstance()
{
	INITCOMMONCONTROLSEX InitCtrls;
	InitCtrls.dwSize = sizeof(InitCtrls);
	InitCtrls.dwICC = ICC_WIN95_CLASSES;
	InitCommonControlsEx(&InitCtrls);

	CWinApp::InitInstance();

	AfxEnableControlContainer();

	CHuashuDlg dlg;
	m_pMainWnd = &dlg;
	dlg.DoModal();

	return FALSE;
}
