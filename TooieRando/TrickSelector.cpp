// TrickSelector.cpp : implementation file
//
#include "stdafx.h"
#include "TooieRando.h"
#include "afxdialogex.h"
#include "TrickSelector.h"
#include "TooieRandoDlg.h"


// TrickSelector dialog

IMPLEMENT_DYNAMIC(TrickSelector, CDialogEx)

TrickSelector::TrickSelector(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_TRICK_DIALOG, pParent)
{

}

TrickSelector::~TrickSelector()
{
}

void TrickSelector::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_TRICK_LIST, validTrickList);

}


BEGIN_MESSAGE_MAP(TrickSelector, CDialogEx)
	ON_NOTIFY(NM_DBLCLK, IDC_TRICK_LIST, &TrickSelector::OnItemdblclickTrickList)
END_MESSAGE_MAP()


// TrickSelector message handlers

BOOL TrickSelector::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	TooieRandoDlg* pParentDlg = (TooieRandoDlg*)GetParent();

	validTrickList.SetExtendedStyle(LVS_EX_FULLROWSELECT);
	validTrickList.InsertColumn(0, "In Logic", LVCFMT_LEFT, 50);
	validTrickList.InsertColumn(1, "Trick Name", LVCFMT_LEFT, 250);
	validTrickList.InsertColumn(2, "Trick Key", LVCFMT_LEFT, 250);

	for (auto trick : pParentDlg->TrickKeys)
	{
		int item = AddElementToListCntrl(validTrickList, trick.trickName.c_str());
		validTrickList.SetItemText(item, 0, trick.active?"true":"false");
		validTrickList.SetItemText(item, 1, trick.trickName.c_str());
		validTrickList.SetItemText(item, 2, trick.key.c_str());

	}


	return TRUE;
}

void TrickSelector::OnItemdblclickTrickList(NMHDR* pNMHDR, LRESULT* pResult)
{
	TooieRandoDlg* pParentDlg = (TooieRandoDlg*)GetParent();
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
	int selectedIndex = pNMItemActivate->iItem;

	if (selectedIndex == -1)
		return;

	pParentDlg->TrickKeys[selectedIndex].active = !pParentDlg->TrickKeys[selectedIndex].active;

	validTrickList.SetItemText(selectedIndex, 0, pParentDlg->TrickKeys[selectedIndex].active ? "true" : "false");

	*pResult = 0;
}
