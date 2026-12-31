#pragma once
#include "afxdialogex.h"


// TrickSelector dialog

class TrickSelector : public CDialogEx
{
	DECLARE_DYNAMIC(TrickSelector)

public:
	TrickSelector(CWnd* pParent = nullptr);   // standard constructor
	virtual ~TrickSelector();

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_TRICK_DIALOG };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	CListCtrl validTrickList;

	afx_msg void OnItemdblclickTrickList(NMHDR* pNMHDR, LRESULT* pResult);
};
