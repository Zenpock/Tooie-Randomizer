// GEDecompressorDlg.h : header file
//
#pragma once
#include "GECompression.h"
#include "afxwin.h"
#include "afxcmn.h"
#include "rnc_deco.h"
#include "erzdec.h"
#include "n643docompression.h"
#include "n64_cic_nus_6105.h"
#include "NintendoEncoder.h"
#include <string>
#include <algorithm>
#include "RandomizedObject.h"
#include "RewardObject.h"
#include "MoveObject.h"
#include "ScriptEdit.h"
#include "OptionData.h"
#include "resource.h"
#include "LogicGroup.h"
#include "LogicHandler.h"
#include "HelperFunctions.h"
#include "Dialogs.h"
#include <map>


#define UPDATE_LIST (WM_APP + 1)
#define UPDATE_PROGRESS_BAR (WM_APP + 2)

struct ListUpdateStruct
{
	unsigned long address;
	int fileSizeUncompressed;
	int fileSizeCompressed;
	int fileSizeOriginal;
	CString type;
	CString internalName;
	CString tempLocation;
};

// CGEDecompressorDlg dialog
class TooieRandoDlg : public CDialog
{
// Construction
public:
	TooieRandoDlg(CWnd* pParent = NULL);	// standard constructor
// Dialog Data
	enum { IDD = IDD_GEDECOMPRESSOR_DIALOG };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support


// Implementation
protected:
	HICON m_hIcon;

	// Generated message map functions
	virtual BOOL OnInitDialog();
	void TooieRandoDlg::AddOption(CString optionName, bool active, std::vector<int> flags);
	void TooieRandoDlg::AddOption(CString optionName, bool active, CString customCommands);
	void TooieRandoDlg::AddSpecialOption(CString optionName, bool active, int optionID);
	bool TooieRandoDlg::CheckOptionActive(std::string lookupID);
	OptionData TooieRandoDlg::GetOption(std::string lookupID);
	void TooieRandoDlg::AddOption(OptionData option);
	void TooieRandoDlg::SaveSeedToFile();
	void ClearSpoilers();
	void AddSpoilerToLog(std::string spoiler);
	std::string GetOptionFilePath();
	void SetupOptions(std::vector<int>, std::map<int, int>);
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()
public:
	afx_msg LRESULT AddListEntry(WPARAM, LPARAM);
	afx_msg LRESULT UpdateProgressBar(WPARAM, LPARAM);
	afx_msg void OnBnClickedButton1();
	CComboBox m_gameselection;
	afx_msg void OnBnClickedCompressfilebutton();
	afx_msg void OnBnClickedDecompressgame();
	static UINT DecompressGameThread( LPVOID pParam );
	LRESULT TooieRandoDlg::OnThreadComplete(WPARAM wParam, LPARAM lParam);
	static void ToUpdateProgressBar(TooieRandoDlg* dlg, int curSpot, int romSize);
	static int GetZLibGameName(CString gameNameStr);
	static bool ReadROM(CString gameNameStr, CString fileLocation, unsigned char*& GameBuffer, int& romSize, CString& folderPath);
	static bool AllocateInput(int offset, unsigned char*& Buffer, unsigned char* GameBuffer, int& endSize, int romSize);
	static void WriteASCIIFile(CString filename, unsigned char* outputDecompressed, int fileSize, bool appendFile);
	static void WriteResult(bool genTextFile, CString filename, unsigned char* outputDecompressed, int fileSize, bool appendFile);
	static int DecompressZLibSpot(GECompression* compressed, bool genText, int offset, unsigned char* GameBuffer, int romSize, int GAME, CString folderPath, CString &internalName, int expectedSize, CString& tempLocation, int& fileSizeCompressed, CString& type, unsigned long printedAddress, bool printBank, unsigned printbankAddress);
	static int DecompressZLibSpot(GECompression* compressed, bool genText, int offset, unsigned char* GameBuffer, int romSize, int GAME, CString folderPath, CString &internalName, int expectedSize, CString& tempLocation, int& fileSizeCompressed, CString& type, unsigned long printedAddress, bool printBank, unsigned printbankAddress, int offsetToName,int nameSize);
	static void WriteBinaryFile(CString filename, unsigned char* outputDecompressed, int fileSize, bool appendFile);
	void WriteIntToBuffer(unsigned char* Buffer, int address, int data, int size);
	static void DecompressZLibAtPosition(CString gameNameStr, TooieRandoDlg* dlg, CString filein, unsigned long start,int GAME);
	static void DecompressZLibAtPosition(CString gameNameStr, TooieRandoDlg* dlg, CString filein, unsigned long start, int GAME, int& compressedSize);
	static void DecompressZLibFromTable(CString gameNameStr, TooieRandoDlg* dlg, CString filein, unsigned long start, unsigned long end, int step, int GAME, unsigned long tblOffset, int shift, int multiplier, int offset, bool isScripts);
	static void DecryptBTFile(int fileNumber, unsigned char* input, unsigned char* output, int size);
	static void ReceivedNewROM(TooieRandoDlg* dlg, CString fileLocation, unsigned char* GameBuffer, int romSize);
	int GetIntFromROM(int address, int length);
	void ReplaceObject(int sourceIndex, int insertIndex);
	int GetObjectFromID(int objectID);
	int GetMoveFromID(int moveID);

	void ReplaceFileDataAtAddress(int address, CString filepath,int size, unsigned char* buffer);
	void InjectFile(CString filePath,int index);
	static unsigned long GetSizeFile(CString filename);
	afx_msg void OnBnClickedButton3();
	CButton m_devMode;

	CButton m_debugMode;
	CEdit m_debugLevel;

	CButton m_logicEditorButton;
	CButton m_logicCheckButton;
	CButton m_reRandomizeButton;
	CButton m_exportOptionsButton;
	CButton m_importOptionsButton;
	CButton m_performanceCheckButton;

	CListCtrl m_list;
	CListCtrl option_list;
	int fileCount;
	static void AddRowData(TooieRandoDlg* dlg, unsigned long address,  int fileSizeCompressed, int fileSizeUncompressed, CString internalName, CString tempLocation, CString type);
	CProgressCtrl m_progressBar;
	CEdit m_progress_description;
	CEdit m_internal_search;
	afx_msg void OnLvnItemchangedListdecompressedfiles(NMHDR *pNMHDR, LRESULT *pResult);
	unsigned char ReturnASCIIChar(unsigned char asciiByte);
	CString strROMPath;
	CString gameNameStr;

	struct TrickKey {
		bool active = true;
		std::string key = "";
		std::string trickName = "";
	};
	static std::vector<TrickKey> TrickKeys;

	static std::vector<OptionData> OptionObjects;
	int assetTableStart;
	int syscallTableStart;
	int core1Start;
	int core2Start;
	int core3Start;
	int core4Start;
	static bool TooieRandoDlg::genText;
	CString directory;
	CWinThread* decompressGamethread;
	bool killThread;
	void KillDecompressGameThread();
	void GetFileDataAtAddress(int address, CString filepath,int size, unsigned char* buffer);
	int GetIntAtAddress(int address, CString filepath, int size);
	void ReplaceFileDataAtAddressResize(int address, CString filepath, int oldsize, int newsize, unsigned char* buffer);
	std::vector<RandomizedObject> RandomizedObjects;
	std::vector<MoveObject> MoveObjects;
	std::vector<Entrance> Entrances;
	CButton m_injectButton;
	CButton m_loadEditedRomButton;

	unsigned char* ROM;
	int ROMSize;
	CString romName;
	~TooieRandoDlg(void);
	CButton m_saveROMButton;
	afx_msg void OnBnClickedButtonsaverom();
	afx_msg void OnClose();
	BOOL hiddenExec (PTSTR pCmdLine, CString currentDirectory);
	BOOL hiddenExec (PTSTR pCmdLine, CString currentDirectory, int& errorCode);
	BOOL hiddenExec (PTSTR pCmdLine, CString currentDirectory, int& errorCode, int waitTime);
	CEdit m_hexView;
	CEdit mSearch;
	afx_msg void OnBnClickedButtonsearch();
	int lastSearchSpot;
	CEdit mFile;
	CButton mCompressEncryptedButton;
	CEdit mEncryptedFileNumber;
	unsigned short StringToUnsignedShort(CString inString);
	CStatic mFileNumberStatic;
	CButton mCompressFileButton;
	CButton mDecompressFileButton;
	bool stopNow = false;
	int FindItemInListCtrl(CListCtrl& listCtrl, const CString& searchText, int columnIndex);
    CEdit SeedEntry;
	CEdit VariableEdit;
	CListBox SelectionList;
	CButton SelectionListAdd;
	CButton SelectionListRemove;
	CComboBox LogicSelector;

	//Location, Source
	std::vector<std::pair<int, int>> plannedItems;
	std::vector<std::pair<int, int>> plannedWarps;
	//Object to Hint, DialogID
	std::vector<std::pair<int, int>> plannedHints;

	std::vector<LogicGroup::LogicFileData> LogicFilePaths;
	afx_msg void LoadElements();
	afx_msg void RandomizeElements();
	afx_msg void ReRandomize();

	void TooieRandoDlg::ApplyHint(HintDialog&, RandomizedObject&, RandomizedObject&, bool, std::string);
	std::set<int> TooieRandoDlg::GetIdsFromNameSelection(std::vector<std::string> names);


	std::unordered_map<int,LogicGroup> LogicGroups;
	void TooieRandoDlg::LoadEntrances(bool useGameData = true);
	void TooieRandoDlg::LoadPlando(std::string path = PlandoSettingsFile);
	void TooieRandoDlg::LoadTrickKeys(std::string path = TrickSettingsFile);
	void TooieRandoDlg::ConnectWarp(int entrance, int exit);
	void TooieRandoDlg::RandomizeWarps(LogicHandler::AccessibleThings& state);
	void TooieRandoDlg::SetMovePrice(int source, int price);
	int TooieRandoDlg::GetEntranceByID(int entranceID);
	std::vector<int> GetAllEntrancesInShuffleGroup(int shuffleGroup);
	void TooieRandoDlg::SetupMoveData(int source, int target);
	void TooieRandoDlg::CreateTempFile(CString filePath);
	static CString GetTempFileString(CString filePath);
    void TooieRandoDlg::ClearReward(int itemType,int itemFlag);
    int TooieRandoDlg::FindRewardFlagOffset(int itemType, int itemFlag);
    void TooieRandoDlg::ClearRewards();
    bool TooieRandoDlg::CanBeReward(int itemType);
    int TooieRandoDlg::GetReward(int itemType, int itemFlag);
	int TooieRandoDlg::GetScriptIndex(CString scriptId);
	CString GetScriptString(CString scriptId);
	int TooieRandoDlg::GetAssetIndex(CString assetAddress);
	void TooieRandoDlg::LoadOptions(CString);
    void TooieRandoDlg::LoadObjects(bool);
    void TooieRandoDlg::RandomizeObjects(LogicHandler::AccessibleThings state);
    void TooieRandoDlg::PlaceObjectIntoLevelGroup(int mapID,RandomizedObject& object);
	int TooieRandoDlg::FindUnusedRewardObject(std::vector<int> objects);
	int TooieRandoDlg::GetLevelIndexFromMapId(int MapID);
	int TooieRandoDlg::FindFreeLocationInLevel(std::vector<int> locations, int levelIndex);
	std::vector<int> FindFreeLocationsInLevel(std::vector<int> locations, int levelIndex);
    void TooieRandoDlg::SetReward(int itemType, int itemFlag, int value);
    void TooieRandoDlg::SetRewardScript(int reward, Collectable item, int itemFlag);
    void TooieRandoDlg::LoadScriptEdits();
    afx_msg void OnEnChangeSeedEntry();
	afx_msg void OnDblclkListdecompressedfiles(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnRclickListdecompressedfiles(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnBnClickedDecompressgame2();
	afx_msg void OnDblclkOptionList(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnEnChangeIdPreviewClose();
	afx_msg void OnEnChangeVariableEdit();
	afx_msg void OnBnClickedSelectAdd();
	afx_msg void OnBnClickedSelectRemove();
	afx_msg void OnBnClickedLogicEditorButton();
	void LoadLogicFileOptions();
	void UpdateLogicSelector();
	void OnBnClickedLogicCheck();
	afx_msg void OnClickedDevmode();
	afx_msg void OnBnClickedLogicTrackerButton();
	void SaveOptions(CString settingsFile);
	afx_msg void OnBnClickedExportSettingsButton();
	afx_msg void OnBnClickedImportSettingsButton();
	afx_msg void OnItemclickOptionList(NMHDR* pNMHDR, LRESULT* pResult);
	bool EditDialogFileByAddress(std::string dialog, int lineLengthOffset, std::string dialogToSet);
	bool EditDialogFileByPath(CString filepath, int lineLengthOffset, std::string dialogToSet);
	void RedrawSelectionList(int OptionIndex);
	void OnIdok();
	afx_msg void OnBnClickedPlandoButton();
	afx_msg void OnEnChangeSearchInternal();
	afx_msg void OnBnClickedDebugToggle();
	afx_msg void OnEnChangeDebugLevel();
	afx_msg void OnBnClickedPerformanceCheck();
	afx_msg void OnBnClickedValidTricks();
};

UINT RandomizationThread(LPVOID pParam);
