// GEDecompressorDlg.cpp : implementation file
//

#include "stdafx.h"
#include "TooieRando.h"
#include "LogicCreator.h"
#include "LogicTracker.h"

#include "TooieRandoDlg.h"
#include ".\TooieRandodlg.h"
#include "Props.h"
#include <sstream>
#include <iostream>
#include <iomanip>
#include <fstream>
#include <istream>
#include <string>
#include <cstring>
#include <vector>
#include <map>
#include "CChangeLength.h"


using namespace std;
#ifdef _DEBUG
#define new DEBUG_NEW
#endif
#include <random>
#include "Worlds.h"
#include <set>
#include "DataPaths.h"
#include "Regions.h"
#include "PlannedItemsMenu.h"
#include "TrickSelector.h"


#define PI           3.14159265358979323846  /* pi */
// CAboutDlg dialog used for App About

using namespace std::chrono;

class CAboutDlg : public CDialog
{
public:
	CAboutDlg();

	// Dialog Data
	enum { IDD = IDD_ABOUTBOX };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	// Implementation
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialog(CAboutDlg::IDD)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialog)
END_MESSAGE_MAP()


// CGEDecompressorDlg dialog
bool Randomize = false; //Used to determine whether the decompression should trigger an event after it finishes
std::map<CString, std::pair<int,CString>> files; //ID, file path
default_random_engine generator;
CChangeLength* m_pChangeLength;  // Pointer to the dialog for extending allocated asset
std::vector<OptionData> TooieRandoDlg::OptionObjects; //Stores the object data for options
int selectedOption = -1;
std::vector<RewardObject> RewardObjects; //Stores the object indexes that are originally reward objects
std::vector<ScriptEdit> ScriptEdits; //The edits to make to reward object spawning scripts



std::vector<TooieRandoDlg::TrickKey> TooieRandoDlg::TrickKeys;

bool failedGeneration = false;

//Store the location id and the flag associated with it
std::map<int, int> rewardAssociations;

std::vector<std::pair<int, int>> FinalRandomizedSet; //List of all of the items in their final swapped location

int seed = 0;
std::vector< std::vector<int>> levelObjects(10); //Contains the indices from ObjectData which objects are in what level with storage being [LevelIndex][]
bool TooieRandoDlg::genText = false;
typedef std::vector<int> MapIDGroup;

std::string Version = "V.1 .3 .0  ";

MapIDGroup IOH = {0x0AA4,0x0AA5,0x0AA6,0x0AA7,0x0AA8,0x0AA9,0x0AAA,0x0AAB,0x0AAC,0x0AAF,0x0AB0,0x0AB1,0x0A96,0x0AC8,0x0A97,0x0A98,0x0A99,0x0A9A};
MapIDGroup MT = {0x0A0B,0x0A0C,0x0A0D,0x0A0E,0x0A0F,0x0A10,0x0A11,0x0A19,0x0A1A,0x0A1B,0x0A1D,0x0A1E,0x0ACC,0x0ACD,0x0ACE,0x0ACF,0x0A03,0x0A04,0xA02}; //SM counts as MT
MapIDGroup GGM = {0x0A1C,0x0A1F,0x0A20,0x0A21,0x0A22,0x0A23,0x0A24,0x0A25,0x0A26,0x0A27,0x0A28,0x0A29,0x0A2C,0x0A2D,0x0A2E,0x0A2F,0x0A30,0x0A31,0x0A3E,0x0A7B,0x0AB8,0x0AB9};
MapIDGroup HFP = {0x0A7C,0x0A7D,0x0A7E,0x0A7F,0x0A80,0x0A81,0x0A82,0x0A83,0x0A84,0x0A85,0x0A86,0x0A87,0x0A88,0x0A89,0x0A8A,0x0AC6 };
MapIDGroup TDL = {0x0A67,0x0A68,0x0A69,0x0A6A,0x0A6B,0x0A6C,0x0A6D,0x0A6E,0x0A6F,0x0A70,0x0A73,0x0A77,0x0A78};
MapIDGroup CCL = {0x0A8B,0x0A8C,0x0A8D,0x0A8E,0x0A8F,0x0A92,0x0A93,0x0A94,0x0A95};
MapIDGroup GI = {0x0A55,0x0A56,0x0A57,0x0A58,0x0A59,0x0A5A,0x0A5B,0x0A5C,0x0A5D,0x0A5E,0x0A5F,0x0A60,0x0A61,0x0A62,0x0A63,0x0A64,0x0A65,0x0A66,0x0A74,0x0A7A,0x0AB7,0x0AC7,0x0ADC};
MapIDGroup WW = {0x0A2A,0x0A2B,0x0A32,0x0A33,0x0A34,0x0A35,0x0A36,0x0A37,0x0A38,0x0A39,0x0A3A,0x0A3B,0x0A3C,0x0A3F,0x0A40,0x0A41,0x0A4E,0x0A79,0x0ACB};
MapIDGroup JRL = {0x0AFB,0x0A42,0x0A43,0x0A44,0x0A46,0x0A49,0x0A4B,0x0A4C,0x0A4D,0x0A4F,0x0A51,0x0A54,0x0AD6,0x0A75,0x0AFC,0x0AFD,0x0AFE};
MapIDGroup CK = { 0x0AB2,0xAB3,0xAB4,0xAB5};
std::vector<MapIDGroup> mapIDGroups{IOH,MT,GGM,WW,JRL,TDL,HFP,GI,CCL,CK};

TooieRandoDlg::TooieRandoDlg(CWnd* pParent /*=NULL*/)
	: CDialog(TooieRandoDlg::IDD, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void TooieRandoDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_DEVMODE, m_devMode);
	DDX_Control(pDX, IDC_LISTDECOMPRESSEDFILES, m_list);
	DDX_Control(pDX, IDC_OPTION_LIST, option_list);
	DDX_Control(pDX, IDC_PROGRESS, m_progressBar);
	DDX_Control(pDX, IDC_PROGRESS_DESCRIPTION, m_progress_description);
	DDX_Control(pDX, IDC_BUTTON3, m_injectButton);
	DDX_Control(pDX, IDC_BUTTONSAVEROM, m_saveROMButton);
	DDX_Control(pDX, IDC_DECOMPRESSGAME, m_loadEditedRomButton);
    DDX_Control(pDX, IDC_SEED_ENTRY, SeedEntry);
	DDX_Control(pDX, IDC_VARIABLE_EDIT, VariableEdit);
	DDX_Control(pDX, IDC_SELECT_LIST, SelectionList);
	DDX_Control(pDX, IDC_SELECT_ADD, SelectionListAdd);
	DDX_Control(pDX, IDC_SELECT_REMOVE, SelectionListRemove);
	DDX_Control(pDX, IDC_LOGICSELECTOR, LogicSelector);
	DDX_Control(pDX, IDC_LOGIC_EDITOR_BUTTON, m_logicEditorButton);
	DDX_Control(pDX, IDC_LOGIC_CHECK, m_logicCheckButton);
	DDX_Control(pDX, IDC_BUTTON4, m_reRandomizeButton);
	DDX_Control(pDX, IDC_SEARCH_INTERNAL, m_internal_search);
	DDX_Control(pDX, IDC_DEBUG_TOGGLE, m_debugMode);
	DDX_Control(pDX, IDC_DEBUG_LEVEL, m_debugLevel);
	DDX_Control(pDX, IDC_PERFORMANCE_CHECK, m_performanceCheckButton);

}

BEGIN_MESSAGE_MAP(TooieRandoDlg, CDialog)
	ON_MESSAGE(WM_USER + 1, &TooieRandoDlg::OnThreadComplete)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_COMPRESSFILEBUTTON, OnBnClickedCompressfilebutton)
	ON_BN_CLICKED(IDC_DECOMPRESSGAME, OnBnClickedDecompressgame)
	ON_BN_CLICKED(IDC_BUTTON3, OnBnClickedButton3)
	ON_NOTIFY(LVN_ITEMCHANGED, IDC_LISTDECOMPRESSEDFILES, &TooieRandoDlg::OnLvnItemchangedListdecompressedfiles)
	ON_MESSAGE(UPDATE_LIST, AddListEntry)
	ON_MESSAGE(UPDATE_PROGRESS_BAR, UpdateProgressBar)
	ON_BN_CLICKED(IDC_BUTTONSAVEROM, &TooieRandoDlg::OnBnClickedButtonsaverom)
	ON_WM_CLOSE()
	ON_BN_CLICKED(IDC_BUTTONSEARCH, &TooieRandoDlg::OnBnClickedButtonsearch)
	ON_WM_CONTEXTMENU()
	ON_NOTIFY(NM_RCLICK, IDC_LISTDECOMPRESSEDFILES, &TooieRandoDlg::OnRclickListdecompressedfiles)
	ON_NOTIFY(NM_DBLCLK, IDC_LISTDECOMPRESSEDFILES, &TooieRandoDlg::OnDblclkListdecompressedfiles)
	ON_EN_CHANGE(IDC_SEED_ENTRY, &TooieRandoDlg::OnEnChangeSeedEntry)
    ON_BN_CLICKED(IDC_BUTTON4, &TooieRandoDlg::ReRandomize)
	ON_BN_CLICKED(IDC_DECOMPRESSGAME2, &TooieRandoDlg::OnBnClickedDecompressgame2)
	ON_NOTIFY(NM_DBLCLK, IDC_OPTION_LIST, &TooieRandoDlg::OnDblclkOptionList)
	ON_EN_CHANGE(IDC_VARIABLE_EDIT, &TooieRandoDlg::OnEnChangeVariableEdit)
	ON_BN_CLICKED(IDC_SELECT_ADD, &TooieRandoDlg::OnBnClickedSelectAdd)
	ON_BN_CLICKED(IDC_SELECT_REMOVE, &TooieRandoDlg::OnBnClickedSelectRemove)
	ON_BN_CLICKED(IDC_LOGIC_EDITOR_BUTTON, &TooieRandoDlg::OnBnClickedLogicEditorButton)
	ON_BN_CLICKED(IDC_LOGIC_CHECK, &TooieRandoDlg::OnBnClickedLogicCheck)
	ON_BN_CLICKED(IDC_DEVMODE, &TooieRandoDlg::OnClickedDevmode)
	ON_BN_CLICKED(IDC_LOGIC_TRACKER_BUTTON, &TooieRandoDlg::OnBnClickedLogicTrackerButton)
	ON_BN_CLICKED(IDC_EXPORT_SETTINGS_BUTTON, &TooieRandoDlg::OnBnClickedExportSettingsButton)
	ON_BN_CLICKED(IDC_IMPORT_SETTINGS_BUTTON, &TooieRandoDlg::OnBnClickedImportSettingsButton)
	ON_NOTIFY(NM_CLICK, IDC_OPTION_LIST, &TooieRandoDlg::OnItemclickOptionList)
	ON_COMMAND(IDOK, &TooieRandoDlg::OnIdok)
	ON_BN_CLICKED(IDC_PLANDO_BUTTON, &TooieRandoDlg::OnBnClickedPlandoButton)
	ON_EN_CHANGE(IDC_SEARCH_INTERNAL, &TooieRandoDlg::OnEnChangeSearchInternal)
	ON_BN_CLICKED(IDC_DEBUG_TOGGLE, &TooieRandoDlg::OnBnClickedDebugToggle)
	ON_EN_CHANGE(IDC_DEBUG_LEVEL, &TooieRandoDlg::OnEnChangeDebugLevel)
	ON_BN_CLICKED(IDC_PERFORMANCE_CHECK, &TooieRandoDlg::OnBnClickedPerformanceCheck)
	ON_BN_CLICKED(IDC_VALID_TRICKS, &TooieRandoDlg::OnBnClickedValidTricks)
END_MESSAGE_MAP()


// CGEDecompressorDlg message handlers

int GetSizeFile(CString filename)
{
	FILE* inFile = fopen(filename, "rb");
	
	if (inFile == 0)
		return 0;

	fseek(inFile, 0, SEEK_END);
	int fileSize = ftell(inFile);
	fclose(inFile);
	return fileSize;
}

struct FoundDLImageData
{
	bool found[7];
	int widths[7];
	int heights[7];
	int uls[7];
	int ult[7];
	int lrs[7];
	int lrt[7];
	CString files[7];
	unsigned long addresses[7];

	FoundDLImageData()
	{
		for (int x = 0; x < 7; x++)
			found[x] = false;
	}
};

BOOL TooieRandoDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	// Add "About..." menu item to system menu.

	// IDM_ABOUTBOX must be in the system command range.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	fileCount = 0;
	killThread = false;
	lastSearchSpot = -1;

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != NULL)
	{
		CString strAboutMenu;
		strAboutMenu.LoadString(IDS_ABOUTBOX);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// Set the icon for this dialog.  The framework does this automatically
	//  when the application's main window is not a dialog
	SetIcon(m_hIcon, TRUE);			// Set big icon
	SetIcon(m_hIcon, FALSE);		// Set small icon

	
	// TODO: Add extra initialization here
	char tempFolder[8000];
	::GetCurrentDirectory(8000, tempFolder);
	directory.Format("%s\\", tempFolder);

	decompressGamethread = NULL;

	ROM = NULL;
	romName = "Banjo Tooie";
	ROMSize = 0;

	//Setup Option List
	option_list.InsertColumn(0, "Active", LVCFMT_LEFT, 70);
	option_list.InsertColumn(1, "Options", LVCFMT_LEFT, 200);
	option_list.InsertColumn(2, "Variables", LVCFMT_LEFT, 200);
	//option_list.InsertColumn(3, "IndexData", LVCFMT_LEFT, 70);

	LoadOptions(GetOptionFilePath().c_str());



	srand(time(NULL));
	seed = std::rand();
	CString seedStr;
	seedStr.Format("%d", seed);
	SeedEntry.SetWindowTextA(seedStr);
	option_list.SetExtendedStyle(LVS_EX_FULLROWSELECT|LVS_EX_GRIDLINES);

	LoadLogicFileOptions();


	return TRUE;  // return TRUE  unless you set the focus to a control
}
/// <summary>
/// Checks if the option with the provided ID has been set as active
/// </summary>
/// <returns></returns>
bool TooieRandoDlg::CheckOptionActive(std::string lookupID)
{
	return OptionData::CheckOptionActive(lookupID,OptionObjects);
}
/// <summary>
/// Checks if the option with the provided ID has been set as active
/// </summary>
/// <returns></returns>
OptionData TooieRandoDlg::GetOption(std::string lookupID)
{
	return OptionData::GetOption(lookupID,OptionObjects);
}

void TooieRandoDlg::AddOption(OptionData option)
{
	OptionObjects.push_back(option);
	if (option.hidden)
		return;
	LVITEM lv;
	lv.iItem = option_list.GetItemCount();
	lv.iSubItem = 0;
	lv.pszText = "optionName";
	lv.mask = LVIF_TEXT;
	int item = option_list.InsertItem(&lv);
	if (option.alwaysTrue)
	{
		option_list.SetItemText(item, 0, "Always");
	}
	else
	{
		if (option.active)
			option_list.SetItemText(item, 0, "Y");
		else
			option_list.SetItemText(item, 0, "N");
	}
	option_list.SetItemData(lv.iItem, OptionObjects.size()-1);
	option_list.SetItemText(item, 1, option.optionName);
	if (option.OptionType == "commands")
	{
		option_list.SetItemText(item, 2, option.customCommands.c_str());
	}
	else if (option.lookupId != "" && option.currentValue=="")
	{
		CString str;
		str.Format("%d", option.lookupId.c_str());
		option_list.SetItemText(item, 2, str);
	}
	else if(option.OptionType == "flags")
	{ 
		CString flagStr;
		for (int i = 0; i < option.flags.size(); i++)
		{
			CString tempFlagStr;
			tempFlagStr.Format("%X ", option.flags[i]);
			flagStr += tempFlagStr;
		}
		option_list.SetItemText(item, 2, flagStr);
	}
	else
	{
		option_list.SetItemText(item, 2, option.currentValue);
	}
	//option_list.SetItemText(item, 3, std::to_string(OptionObjects.size() - 1).c_str());
}

/// <summary>
/// According to the option object list setup the options according to the option type designated.
/// Places the majority of the setup for these options in the gcgame script
/// Flags to Set is so we can bring flags from Rando and manually force them to on
/// Inventory To Give is used to give items on game start
/// </summary>
void TooieRandoDlg::SetupOptions(std::vector<int> flagsToSet = {}, std::map<int, int> InventoryToGive = {})
{
	//This is the address right after the last piece of static code
	int endOfCodeAddress = 0x210;
	char* endPtr;
	if (files.find("gcgame") == files.end())
	{
		return;
	}
	CString gameStartFileLocation = files["gcgame"].second;
	CreateTempFile(gameStartFileLocation);
	CString editableFile = TooieRandoDlg::GetTempFileString(gameStartFileLocation);
	char message[256];
	int commandsUsed = 0;
	std::vector<int> trueFlags (flagsToSet);
	std::vector<int> falseFlags;

	for (int i = 0; i < OptionObjects.size(); i++)
	{
		for (int j = 0; j < OptionObjects[i].flags.size(); j++)
		{
			//TODO: Add something other than lookupid to check if we set the flags because I will probably want to be able to tell if a certain flag switch is done
			if (OptionObjects[i].randomizerExclusive)
				continue;
			
			if ((OptionObjects[i].active && !OptionObjects[i].invertFlag) || (!OptionObjects[i].active && OptionObjects[i].invertFlag))
			{
				if (OptionObjects[i].flags[j] < 0)
				{
					//This gets the spawn flag
					trueFlags.push_back(rewardAssociations[-OptionObjects[i].flags[j]]);
				}
				else
				{
					trueFlags.push_back(OptionObjects[i].flags[j]);
				}
			}
			else
			{
				//Unused for the moment
				falseFlags.push_back(OptionObjects[i].flags[j]);
			}
		}
	}
	
	//Setup The File edits needed for specific options
	for (int i = 0; i < OptionObjects.size(); i++)
	{	
		if (OptionObjects[i].randomizerExclusive||(OptionObjects[i].optionFileIndex.IsEmpty() && OptionObjects[i].OptionType != "commands"))
			continue;
		if (OptionObjects[i].active)
		{
			if (OptionObjects[i].OptionType == "commands")
			{
				std::vector<unsigned char> buffer;
				for (int j = 0; j < OptionObjects[i].customCommands.length(); j += 2)
				{
					char* endptr;
					buffer.push_back(strtol(CString(OptionObjects[i].customCommands[j]) + (OptionObjects[i].customCommands[j + 1]), &endptr, 16));
				}
				ReplaceFileDataAtAddress(endOfCodeAddress + commandsUsed * 4, editableFile, OptionObjects[i].customCommands.length() / 2, &buffer[0]);
				commandsUsed += OptionObjects[i].customCommands.length() / 8;
			}
			else if (OptionObjects[i].OptionType == "value")
			{
				if (OptionObjects[i].optionFileIndex.IsEmpty()||files.find(OptionObjects[i].optionFileIndex) == files.end())
				{
					return;
				}
				CString originalFileLocation = files[OptionObjects[i].optionFileIndex].second;
				std::vector<unsigned char> buffer(1, 0);
				int value = OptionObjects[i].GetCurrentValueInt();
				WriteIntToBuffer(buffer.data(), 0, value, 1);
				char* endptr;
				int offset = strtol(OptionObjects[i].optionFileOffset, &endptr, 16);
				ReplaceFileDataAtAddress(offset, originalFileLocation, 1, &buffer[0]);
				InjectFile(originalFileLocation, files[OptionObjects[i].optionFileIndex].first);
			}
			else if (OptionObjects[i].OptionType == "mapedits")
			{
				if (files.find(OptionObjects[i].optionFileIndex) == files.end())
				{
					return;
				}
				CString originalFileLocation = files[OptionObjects[i].optionFileIndex].second;
				std::vector<unsigned char> buffer;

				if (OptionObjects[i].currentValue.GetLength() % 2 == 0)
				{
					for (int j = 0; j < OptionObjects[i].currentValue.GetLength(); j += 2)
					{
						CString byteString = OptionObjects[i].currentValue.Mid(j, 2); // Extract two characters
						int byte = std::strtol(byteString, nullptr, 16); // Convert hex to integer
						buffer.push_back(static_cast<unsigned char>(byte));
					}
				}

				char* endptr;
				int offset = strtol(OptionObjects[i].optionFileOffset, &endptr, 16);
				ReplaceFileDataAtAddress(offset, originalFileLocation, buffer.size(), &buffer[0]);
				InjectFile(originalFileLocation, files[OptionObjects[i].optionFileIndex].first);
			}
		}
		else
		{
			if (OptionObjects[i].OptionType == "value")
			{
				if (files.find(OptionObjects[i].optionFileIndex) == files.end())
				{
					return;
				}
				CString originalFileLocation = files[OptionObjects[i].optionFileIndex].second;
				std::vector<unsigned char> buffer(2,0);
				int value = OptionObjects[i].GetDefaultValueInt();
				WriteIntToBuffer(buffer.data(), 0, value, 2);
				char* endptr;
				int offset = strtol(OptionObjects[i].optionFileOffset, &endptr, 16);
				ReplaceFileDataAtAddress(offset, originalFileLocation, 2, &buffer[0]);
				InjectFile(originalFileLocation, files[OptionObjects[i].optionFileIndex].first);
			}
			else if (OptionObjects[i].OptionType == "mapedits")
			{
				if(files.find(OptionObjects[i].optionFileIndex) == files.end())
				{
					return;
				}
				CString originalFileLocation = files[OptionObjects[i].optionFileIndex].second;
				std::vector<unsigned char> buffer;

				if (OptionObjects[i].currentValue.GetLength() % 2 == 0)
				{
					for (int j = 0; j < OptionObjects[i].defaultValue.GetLength(); j += 2)
					{
						CString byteString = OptionObjects[i].currentValue.Mid(j, 2); // Extract two characters
						int byte = std::strtol(byteString, nullptr, 16); // Convert hex to integer
						buffer.push_back(static_cast<unsigned char>(byte));
					}
				}

				char* endptr;
				int offset = strtol(OptionObjects[i].optionFileOffset, &endptr, 16);
				ReplaceFileDataAtAddress(offset, originalFileLocation, buffer.size(), &buffer[0]);
				InjectFile(originalFileLocation, files[OptionObjects[i].optionFileIndex].first);
			}
		}
	}

	std::vector<unsigned char> buffer(4, 0);


	//This is the load return address then return
	//8FBF0024 8FB00018 8FB1001C 8FB20020 03E00008 27BD0028
	
	//LW RA 0x24 (SP)
	WriteIntToBuffer(buffer.data(), 0, 0x8FBF0024, 4);
	ReplaceFileDataAtAddress(endOfCodeAddress + commandsUsed * 4, editableFile, 4, &buffer[0]);
	buffer.assign(4, 0);
	commandsUsed++;

	//LW S0 0x14 (SP)
	WriteIntToBuffer(buffer.data(), 0, 0x8FB00014, 4);
	ReplaceFileDataAtAddress(endOfCodeAddress + commandsUsed * 4, editableFile, 4, &buffer[0]);
	buffer.assign(4,0);
	commandsUsed++;

	//LW S1 0x18 (SP)
	WriteIntToBuffer(buffer.data(), 0, 0x8FB10018, 4);
	ReplaceFileDataAtAddress(endOfCodeAddress + commandsUsed * 4, editableFile, 4, &buffer[0]);
	buffer.assign(4, 0);
	commandsUsed++;

	//LW S2 0x1C (SP)
	WriteIntToBuffer(buffer.data(), 0, 0x8FB2001C, 4);
	ReplaceFileDataAtAddress(endOfCodeAddress + commandsUsed * 4, editableFile, 4, &buffer[0]);
	buffer.assign(4, 0);
	commandsUsed++;

	//LW S2 0x20 (SP)
	WriteIntToBuffer(buffer.data(), 0, 0x8FB30020, 4);
	ReplaceFileDataAtAddress(endOfCodeAddress + commandsUsed * 4, editableFile, 4, &buffer[0]);
	buffer.assign(4, 0);
	commandsUsed++;

	//JR RA
	WriteIntToBuffer(buffer.data(), 0, 0x03E00008, 4);
	ReplaceFileDataAtAddress(endOfCodeAddress + commandsUsed * 4, editableFile, 4, &buffer[0]);
	buffer.assign(4, 0);
	commandsUsed++;

	//ADDIU SP SP 0x28
	WriteIntToBuffer(buffer.data(), 0, 0x27BD0028, 4);
	ReplaceFileDataAtAddress(endOfCodeAddress + commandsUsed * 4, editableFile, 4, &buffer[0]);
	buffer.assign(4, 0);
	commandsUsed++;

	//Keep all the flags at the end of the file for space
	int startOfInventoryItems = endOfCodeAddress + (commandsUsed + 1) * 4;

	int itemsGiven = 0;
	//Setup giving items if you spawn with them
	for (auto const& Inventory : InventoryToGive)
	{
		buffer.assign(2, 0);
		WriteIntToBuffer(buffer.data(), 0, Inventory.first, 1);
		WriteIntToBuffer(buffer.data(), 1, Inventory.second, 1);
		ReplaceFileDataAtAddress(endOfCodeAddress + commandsUsed * 4 + (itemsGiven % 2)*2, editableFile, 2, &buffer[0]);
		itemsGiven++;
		if(itemsGiven%2 == 1)
			commandsUsed++;
	}
	buffer.assign(4, 0);
	//Keep all the flags at the end of the file for space
	int startOfFlags = endOfCodeAddress + (commandsUsed) * 4;
	for (int flag : trueFlags)
	{
		WriteIntToBuffer(buffer.data(), 0, 0x10000+ flag, 4);
		ReplaceFileDataAtAddress(endOfCodeAddress + commandsUsed * 4, editableFile, 4, &buffer[0]);
		buffer.assign(4, 0);
		commandsUsed++;
	}

	//Start of codestart where all relative references are based
	int CodeStart = 0x50;

	//TODO Replace the pointer to the inventory Giving array
	//Replace the pointer to the start of the inventory array
	buffer.assign(2, 0);
	WriteIntToBuffer(buffer.data(), 0, startOfInventoryItems - CodeStart, 2);
	ReplaceFileDataAtAddress(0x1E2, editableFile, 2, &buffer[0]);


	//Replace the pointer to the start of the flags array
	buffer.assign(2, 0);
	WriteIntToBuffer(buffer.data(), 0, startOfFlags - CodeStart, 2);
	ReplaceFileDataAtAddress(0x196, editableFile, 2, &buffer[0]);

	//Replace the number of flags to set
	buffer.assign(2, 0);
	WriteIntToBuffer(buffer.data(), 0, trueFlags.size(), 2);
	ReplaceFileDataAtAddress(0x19A, editableFile, 2, &buffer[0]);

	InjectFile(editableFile, files["gcgame"].first);
}


TooieRandoDlg::~TooieRandoDlg(void)
{
	
}

LRESULT TooieRandoDlg::AddListEntry(WPARAM wp, LPARAM lp)
{    	
	ListUpdateStruct* listUpdate = ((ListUpdateStruct*)lp);
	CString addressStr;
	addressStr.Format("%08X", listUpdate->address);
    LVITEM lv;
    lv.iItem = fileCount;
    lv.iSubItem = 0;
	lv.pszText = (LPSTR) addressStr.GetBuffer();
    lv.mask = LVIF_TEXT;
    m_list.InsertItem(&lv);
	m_list.SetItemData(fileCount, (DWORD_PTR)listUpdate);
	
	CString fileSizeUncompressedStr;
	fileSizeUncompressedStr.Format("%06X", listUpdate->fileSizeUncompressed);

    LVITEM lv2;
    lv2.iItem = fileCount;
    lv2.iSubItem = 1;
    lv2.pszText = (LPSTR) fileSizeUncompressedStr.GetBuffer();
    lv2.mask = LVIF_TEXT;
	m_list.SetItem(&lv2);   

	CString fileSizeCompressedStr;
	fileSizeCompressedStr.Format("%06X", listUpdate->fileSizeCompressed);

	LVITEM lv3;
    lv3.iItem = fileCount;
    lv3.iSubItem = 2;
    lv3.pszText = (LPSTR) fileSizeCompressedStr.GetBuffer();
    lv3.mask = LVIF_TEXT;
	m_list.SetItem(&lv3);

	LVITEM lv4;
    lv4.iItem = fileCount;
    lv4.iSubItem = 3;
	lv4.pszText = (LPSTR) listUpdate->type.GetBuffer();
    lv4.mask = LVIF_TEXT;
	m_list.SetItem(&lv4);

	LVITEM lv5;
    lv5.iItem = fileCount;
    lv5.iSubItem = 4;
    lv5.pszText = (LPSTR) listUpdate->tempLocation.GetBuffer();
    lv5.mask = LVIF_TEXT;
	m_list.SetItem(&lv5);

	LVITEM lv6;
    lv6.iItem = fileCount;
    lv6.iSubItem = 5;
    lv6.pszText = (LPSTR) listUpdate->internalName.GetBuffer();
    lv6.mask = LVIF_TEXT;
	m_list.SetItem(&lv6);

	files[strlen(listUpdate->internalName) < 1 ? addressStr : listUpdate->internalName] = std::make_pair(fileCount ,  listUpdate->tempLocation);

	fileCount++;

	return 0;
}

LRESULT TooieRandoDlg::UpdateProgressBar(WPARAM wp, LPARAM lp)
{    	
	int progress = (int)lp;
	//m_progressBar.SetPos(progress);

	if (progress == 100)
	{
		//m_progressBar.ShowWindow(SW_HIDE);
	}
	return 0;
}

void TooieRandoDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialog::OnSysCommand(nID, lParam);
	}
}

// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void TooieRandoDlg::OnPaint() 
{
	if (IsIconic())
	{
		CPaintDC dc(this); // device context for painting

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// Center icon in client rectangle
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// Draw the icon
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialog::OnPaint();
	}
}

// The system calls this function to obtain the cursor to display while the user drags
//  the minimized window.
HCURSOR TooieRandoDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}

//Tables type 1
unsigned short bt1Table1;

//Tables type 1 and 2


void TooieRandoDlg::OnBnClickedButton1()
{
	// TODO: Add your control notification handler code here

	
	CString fileOpen;
	CFileDialog m_ldFile(TRUE, "bin", "uploadfile.bin", OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, "Bin File of Codes (*.bin)|*.bin|");
	int didRead = m_ldFile.DoModal();
	if ((didRead == IDCANCEL) || (m_ldFile.GetPathName() == ""))
		return;

	if (didRead == FALSE)
		return;

	CFileDialog m_svFile(FALSE, "bin", (m_ldFile.GetFileName() + ".bin"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, "Bin File of Codes (*.*)|*.*|");
	didRead = m_svFile.DoModal();
	
	if ((didRead == IDCANCEL) || (m_ldFile.GetPathName() == ""))
		return;

	if (didRead == FALSE)
		return;

	CString gameNameStr;
	//m_gameselection.GetWindowText(gameNameStr);
	
	int size = GetSizeFile(m_ldFile.GetPathName());
	if (size > 0)
	{
		FILE* inFile = fopen(m_ldFile.GetPathName(),"rb");
		if (inFile != NULL)
		{
			unsigned char* Buffer;
			Buffer = new unsigned char[size];
			fread(Buffer, 1, size, inFile);
			

			unsigned char* outputDecompressed = NULL;
			int fileSize = 0;
			try
			{
				if (GetZLibGameName(gameNameStr) != -1)
				{
					GECompression compressed;
					compressed.SetPath(directory);
					compressed.SetGame(GetZLibGameName(gameNameStr));
					
					compressed.SetCompressedBuffer(Buffer, size);
					int compressedSize = 0;
					unsigned char* outputDecompressed = compressed.OutputDecompressedBuffer(fileSize, compressedSize);
				}

				if ((outputDecompressed != NULL))
				{
					if (fileSize > 0)
					{
						FILE* outFile = fopen(m_svFile.GetPathName(), "wb");
						for (int x = 0; x < fileSize; x++)
						{
							fwrite(&outputDecompressed[x], 1, 1, outFile);
						}
						fclose(outFile);
					}

					delete [] outputDecompressed;
				}
			}
			catch (...)
			{
				MessageBox("Error decompressing");
			}

			delete [] Buffer;


			fclose(inFile);
		}
		else
		{
			MessageBox("Cannot open input file");
			return;
		}
	}
}

unsigned long TooieRandoDlg::GetSizeFile(CString filename)
{
	FILE* inFile = fopen(filename, "rb");
	
	if (inFile == 0)
		return 0;

	fseek(inFile, 0, SEEK_END);
	unsigned long fileSize = ftell(inFile);
	fclose(inFile);
	return fileSize;
}

void TooieRandoDlg::OnBnClickedCompressfilebutton()
{
	// TODO: Add your control notification handler code here
	CString fileOpen;
	CFileDialog m_ldFile(TRUE, NULL, "compressedfile.bin", OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, "Bin File of Codes (*.*)|*.*|");
	int didRead = m_ldFile.DoModal();
	if ((didRead == IDCANCEL) || (m_ldFile.GetPathName() == ""))
		return;

	if (didRead == FALSE)
		return;

	CString gameNameStr;
	//m_gameselection.GetWindowText(gameNameStr);

	if (GetZLibGameName(gameNameStr) != -1)
	{
		GECompression compressed;
		compressed.SetPath(directory);
		compressed.SetGame(GetZLibGameName(gameNameStr));

		CFileDialog m_svFile(FALSE, "bin", (m_ldFile.GetFileName() + ".bin"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, "Bin File of Codes (*.*)|*.*|");
		didRead = m_svFile.DoModal();
		if ((didRead == IDCANCEL) || (m_svFile.GetPathName() == ""))
			return;

		if (didRead == FALSE)
			return;

		compressed.CompressGZipFile(m_ldFile.GetPathName(), m_svFile.GetPathName(), false);
	}
	else
	{
		MessageBox("Unsupported game, cannot compress");
		return;
	}
}

/// <summary>
/// Get the integer at the current rom up to 4 bytes
/// </summary>
/// <param name="address"></param>
/// <param name="length"></param>
/// <returns></returns>
int TooieRandoDlg::GetIntFromROM(int address,int length)
{
	int output=0;
	if (length > 4)
		return -1;
	for (int i = 0; i < length; i++)
	{
		output = output | ROM[address+i] << ((length-i-1) * 8);
	}

	return output;
}
void TooieRandoDlg::ReceivedNewROM(TooieRandoDlg* dlg, CString fileLocation, unsigned char* GameBuffer, int romSize)
{
	if (romSize > 0)
	{
		dlg->romName = fileLocation;
		dlg->ROMSize = romSize;
		if (dlg->ROM != NULL)
		{
			delete [] dlg->ROM;
			dlg->ROM = NULL;
		}
		dlg->ROM = new unsigned char[romSize];
		memcpy(dlg->ROM, GameBuffer, romSize);
	}
}

void TooieRandoDlg::DecryptBTFile(int fileNumber, unsigned char* input, unsigned char* output, int size)
{
	char rsp[0x20]; 

	unsigned char inputKey[0x10];

	signed short key = (fileNumber - 0x955);

	signed long A2 = 0x10;
	for (signed long V1 = 0; V1 < 0xE; V1+=2)
	{

		signed long T6 = key >> V1;
		signed long T7 = A2 - V1;
		signed long T8 = key << T7;

		signed long T9 = T6 | T8;

		inputKey[V1] = ((T9) & 0xFF);
		inputKey[V1+1] = ((T9 & 0xFF00) & 0xFF);
	}

	inputKey[0x0E] = 0x00;
	inputKey[0x0F] = 0x02;

	char nibbleKeyVersion[0x20];
	for (int x = 0; x < 0x20; x++)
	{
		if ((x % 2) == 0)
			nibbleKeyVersion[x] = ((inputKey[x/2] >> 4) & 0xF);
		else
			nibbleKeyVersion[x] = ((inputKey[x/2]) & 0xF);
	}

	n64_cic_nus_6105(nibbleKeyVersion, rsp, CHL_LEN - 2);
	rsp[CHL_LEN - 2] = rsp[CHL_LEN - 1] = 0;

	unsigned char cicValue[0x10];
	for (int x = 0; x < 0x20; x+=2)
	{
		cicValue[x/2] = (rsp[x] << 4) | rsp[x+1];
	}

	for (int x = 0; x < size; x++)
	{
		unsigned char value = input[x];
		output[x] = value ^ cicValue[x % 0xE];
	}
}
void TooieRandoDlg::DecompressZLibAtPosition(CString gameNameStr, TooieRandoDlg* dlg, CString filein, unsigned long start, int GAME)
{
	int size = 0;
	DecompressZLibAtPosition(gameNameStr, dlg, filein, start, GAME, size);
}
void TooieRandoDlg::DecompressZLibAtPosition(CString gameNameStr, TooieRandoDlg* dlg, CString filein, unsigned long start, int GAME, int& compressedSize)
{

	CString folderPath = filein;
	folderPath = folderPath.Mid(0, (folderPath.ReverseFind('\\') + 1));

	GECompression compressed;
	compressed.SetPath(dlg->directory);
	compressed.SetGame(GAME);

	unsigned char* input;
	int size;
	if (ReadROM(gameNameStr, filein, input, size, folderPath))
	{
		ReceivedNewROM(dlg, filein, input, size);
		unsigned long address;
		CString type = "";
		CString fileNameStr = "";
		address = start;

		CString tempLocation;
		int fileSizeCompressed = -1;
		
			int fileSizeUncompressed = DecompressZLibSpot(&compressed, dlg->genText, address, input, size, GAME, folderPath, fileNameStr, -1, tempLocation, fileSizeCompressed, type, address, false, 0);
			compressedSize = fileSizeCompressed;
			AddRowData(dlg, address, fileSizeCompressed, fileSizeUncompressed, fileNameStr, tempLocation, type);	
	}
}
void TooieRandoDlg::DecompressZLibFromTable(CString gameNameStr, TooieRandoDlg* dlg, CString filein, unsigned long start, unsigned long end, int step, int GAME, unsigned long tblOffset, int shift, int multiplier, int offset,bool isScripts = false)
{
	CString folderPath = filein;
	folderPath = folderPath.Mid(0, (folderPath.ReverseFind('\\') + 1));

	GECompression compressed;
	compressed.SetPath(dlg->directory);
	compressed.SetGame(GAME);

	unsigned char* input;
	int size;
	if (ReadROM(gameNameStr, filein, input, size, folderPath))
	{
		//This should try and determine whether the headers have been changed to be readable or are in their preC
		bool HeadersFixed = true;
		ReceivedNewROM(dlg, filein, input, size);
		for (unsigned long x = start; x < end; x+=step)
		{
			if (dlg->killThread)
				break;
			ToUpdateProgressBar(dlg, (x - start), (end - x));
			unsigned long address;
			CString type = "";
			CString fileNameStr = "";

			if (GAME == BANJOTOOIE)
			{
				address = ((CharArrayToLong(&input[x]) >> shift) * multiplier) + tblOffset + offset;
				unsigned char btType = input[x+3];
				if(!isScripts) //Don't exclude files with an 0x04 in the second table because they are not empty
					if (btType == 0x04) // empty
						continue;

				type.Format("%02X", btType);
				if (btType == 0x1A)
					type += " Encrypted";
			}
			else 
				address = CharArrayToLong(&input[x]) + tblOffset;
			
			CString tempLocation;
			int fileSizeCompressed = -1;
			

			if ((GAME == BANJOTOOIE) && (input[x+3] == 0x1A)) // Encrypted
			{
				unsigned long nextFile = ((CharArrayToLong(&input[x+4]) >> shift) * multiplier) + tblOffset + offset;
				fileSizeCompressed = (nextFile - address);
				unsigned char* compressedCopy = new unsigned char[fileSizeCompressed];
				memcpy(compressedCopy, &input[address], fileSizeCompressed);
				int fileNumber = ((x - 0x5188) / 4);
				fileNameStr.Format("%04X", fileNumber);
				DecryptBTFile(fileNumber, compressedCopy, compressedCopy, fileSizeCompressed);

				int fileSizeUncompressed = DecompressZLibSpot(&compressed, dlg->genText, 0, compressedCopy, fileSizeCompressed, GAME, folderPath, fileNameStr, -1, tempLocation, fileSizeCompressed, type, address, false, 0);
				if (fileSizeUncompressed > 0)
				{
					fileSizeCompressed = (nextFile - address);
					AddRowData(dlg, x, fileSizeCompressed, fileSizeUncompressed, fileNameStr, tempLocation, type);
				}
			}
			else
			{
				int offsetToFileName = -1;
				int fileNameLength = -1;
				
				if(isScripts && HeadersFixed) //If we are trying to decompress scripts get the name data from the header so we can append it to the filename
				{ 
					int firstHalf = input[address - 0x10 + 0x8];
					int secondHalf = input[address - 0x10 + 0x8+1];
					int merged = firstHalf << 8 | secondHalf;
					if (merged > 0x1000)
					{
						HeadersFixed = false;
					}
					else
					{
						offsetToFileName = merged * 4 + 0x28;
						fileNameLength = input[address - 0x10 + 0xE];
					}
				}
				int fileSizeUncompressed = DecompressZLibSpot(&compressed, dlg->genText, address, input, size, GAME, folderPath, fileNameStr, -1, tempLocation, fileSizeCompressed, type, address, false, 0, offsetToFileName, fileNameLength);
				if (fileSizeUncompressed > 0)
				{
					AddRowData(dlg, x, fileSizeCompressed, fileSizeUncompressed, fileNameStr, tempLocation, type);
				}
			}
			
		}

		delete [] input;
	}
}

bool TooieRandoDlg::ReadROM(CString gameNameStr, CString fileLocation, unsigned char*& GameBuffer, int& romSize, CString& folderPath)
{
	folderPath = fileLocation;
	folderPath = folderPath.Mid(0, (folderPath.ReverseFind('\\') + 1));

	
	romSize = GetSizeFile(fileLocation);
	FILE* inFile = fopen(fileLocation,"rb");
	if (inFile == NULL)
	{
		::MessageBox(NULL, "Invalid ROM", "Error", NULL);
		return false;
	}
	
	
	if (romSize == 0)
	{
		fclose(inFile);
		return false;
	}

	fseek(inFile,0,SEEK_END);
	romSize = ftell(inFile);
	rewind(inFile);

	GameBuffer = new unsigned char[romSize+1];
	int readAmt = fread(GameBuffer, 1, romSize, inFile);
	fclose(inFile);

	
	bool byteFlippedROM = false;
	if ((gameNameStr != "Star Fox Adventures (GC) ZLB"))
	{
		if ((GameBuffer[0] == 0x37) || (GameBuffer[0] == 0x08))
			byteFlippedROM = true;
		else if (((GameBuffer[0] == 0x80) || (GameBuffer[0] == 0x3C)) || (CharArrayToLong(&GameBuffer[0]) == 0xE848D316))
			byteFlippedROM = false;
		else
		{
			int iResults = ::MessageBox(NULL, "Invalid ROM, do you want to try and continue?", "Wrong ROM Header", MB_YESNO);
			if (iResults == IDNO)
			{
				delete [] GameBuffer;
				return false;
			}
		}
	}

	if (byteFlippedROM == true)
	{
		if ((romSize % 2) == 1)
		{
			GameBuffer[romSize] = 0;
			romSize++;
		}

		for (int x = 0; x < romSize; x=x+2)
		{
			unsigned char tempSpot = GameBuffer[x];
			GameBuffer[x] = GameBuffer[x+1];
			GameBuffer[x+1] = tempSpot;
		}
	}	
	return true;
}

bool TooieRandoDlg::AllocateInput(int offset, unsigned char*& Buffer, unsigned char* GameBuffer, int& endSize, int romSize)
{
	endSize = maxByteSize;
	if ((offset + maxByteSize) > romSize)
	{
		endSize = (romSize - offset);
	}

	Buffer = new unsigned char[endSize];
	for (int y = 0; y < endSize; y++)
	{
		Buffer[y] = GameBuffer[offset+y];
	}
	return true;
}
int TooieRandoDlg::DecompressZLibSpot(GECompression* compressed, bool genText, int offset, unsigned char* GameBuffer, int romSize, int GAME, CString folderPath, CString &internalName, int expectedSize, CString& tempLocation, int& fileSizeCompressed, CString& type, unsigned long printedAddress, bool printBank, unsigned printbankAddress)
{
	return DecompressZLibSpot(compressed, genText, offset, GameBuffer, romSize, GAME, folderPath, internalName, expectedSize, tempLocation, fileSizeCompressed, type, printedAddress, printBank, printbankAddress,-1,-1);
}
int TooieRandoDlg::DecompressZLibSpot(GECompression* compressed, bool genText, int offset, unsigned char* GameBuffer, int romSize, int GAME, CString folderPath, CString &internalName, int expectedSize, CString& tempLocation, int& fileSizeCompressed, CString& type, unsigned long printedAddress, bool printBank, unsigned printbankAddress, int offsetToName,int nameSize)
{
	int returnSize = 0;
	unsigned char* Buffer = NULL;
	unsigned char* outputDecompressed = NULL;

	try
	{
		int endSize = 0;
		AllocateInput(offset, Buffer, GameBuffer, endSize, romSize);
		
		compressed->SetCompressedBuffer(Buffer, endSize);
		int fileSize = 0;
		outputDecompressed = compressed->OutputDecompressedBuffer(fileSize, fileSizeCompressed);

		if ((outputDecompressed != NULL))
		{
			if (fileSize > 0)
			{
				if ((expectedSize == -1) || (fileSize == expectedSize))
				{
					if (nameSize > 0)
					{
						std::string str(outputDecompressed + offsetToName, outputDecompressed + offsetToName + nameSize);
						internalName = str.c_str();
					}
					if (printBank)
						tempLocation.Format("%s%06X_%06X.bin", folderPath, printedAddress, printbankAddress);
					else if (internalName == "")
						tempLocation.Format("%s%06X.bin", folderPath, printedAddress);
					else
						tempLocation.Format("%s%06X_%s.bin", folderPath, printedAddress, internalName);

					WriteResult(genText, tempLocation, outputDecompressed, fileSize, false);

					returnSize = fileSize;
				}
			}

			delete [] outputDecompressed;
		}

		delete [] Buffer;
	}
	catch (...)
	{
		if (Buffer != NULL)
		{
			delete [] Buffer;
			Buffer = NULL;
		}
		if (outputDecompressed != NULL)
		{
			delete [] outputDecompressed;
			outputDecompressed = NULL;
		}
	}
	return returnSize;
}

int TooieRandoDlg::GetZLibGameName(CString gameNameStr)
{
	return BANJOTOOIE;
}



void TooieRandoDlg::AddRowData(TooieRandoDlg* dlg, unsigned long address, int fileSizeCompressed,  int fileSizeUncompressed, CString internalName, CString tempLocation, CString type)
{
	ListUpdateStruct* listUpdate = new ListUpdateStruct();
	listUpdate->address = address;
	listUpdate->fileSizeUncompressed = fileSizeUncompressed;
	listUpdate->fileSizeCompressed = fileSizeCompressed;
	listUpdate->fileSizeOriginal = fileSizeCompressed;
	listUpdate->internalName = static_cast<LPCTSTR>(internalName);
	listUpdate->tempLocation = static_cast<LPCTSTR>(tempLocation);
	listUpdate->type = type;
	::SendMessage(dlg->m_hWnd, UPDATE_LIST, 0, (LPARAM)listUpdate);
}

void TooieRandoDlg::ToUpdateProgressBar(TooieRandoDlg* dlg, int curSpot,  int romSize)
{
	int progress = (((float)curSpot / (float)romSize) * 100);
	if ((curSpot % 0x10000) == 0)
	{
		if (progress != 100)
			::SendMessage(dlg->m_hWnd, UPDATE_PROGRESS_BAR, 0, (LPARAM)progress);
	}
	if ((progress == 100) && (romSize == curSpot))
		::SendMessage(dlg->m_hWnd, UPDATE_PROGRESS_BAR, 0, (LPARAM)progress);
}

UINT TooieRandoDlg::DecompressGameThread( LPVOID pParam )
{
	TooieRandoDlg* dlg = (TooieRandoDlg*)(pParam);
	CString gameNameStr = "Banjo Tooie";
	CString strROMPath = dlg->strROMPath;
	bool genText = dlg->genText;
	GECompression compressed;
	compressed.SetPath(dlg->directory);

	unsigned char* GameBuffer = NULL;
	try
	{
		if (gameNameStr == "Banjo Tooie")
		{
			int romSize = 0;
			unsigned char* GameBuffer = NULL;
			CString folderPath;
			if (ReadROM(gameNameStr, strROMPath, GameBuffer, romSize, folderPath))
			{
				ReceivedNewROM(dlg, strROMPath, GameBuffer, romSize);
			}
			int region = GameBuffer[0x3E];
			dlg->assetTableStart = 0x5188;
			dlg->syscallTableStart = dlg->GetIntFromROM(0x50E0, 4); 
			dlg->core1Start = int(GameBuffer[0x1076]) << 24 | (int(GameBuffer[0x1077]) - 1 << 16) | dlg->GetIntFromROM(0x107E, 2);
			dlg->core3Start = (dlg->GetIntFromROM(0x1276, 2)<<16) | dlg->GetIntFromROM(0x1282, 2);

			delete [] GameBuffer;

			int game = GetZLibGameName(gameNameStr);
			compressed.SetGame(game);
			if (region == 0x4A) // (J)
			{
				DecompressZLibFromTable(gameNameStr, dlg, strROMPath, 0x00005148, 0x00012AE4 , 4, BANJOTOOIE, 0x00012AE4, 8, 4, 0);
				DecompressZLibFromTable(gameNameStr, dlg, strROMPath, 0x01E308D0, 0x01E316A0 , 4, BANJOTOOIE, 0x01E308D0, 0, 1, 0x10);
			}
			else if (region == 0x55) // (A)
			{
				DecompressZLibFromTable(gameNameStr, dlg, strROMPath, 0x00005148, 0x00012AE4 , 4, BANJOTOOIE, 0x00012AE4, 8, 4, 0);
				DecompressZLibFromTable(gameNameStr, dlg, strROMPath, 0x01E18A80, 0x01E1984C , 4, BANJOTOOIE, 0x01E18A80, 0, 1, 0x10);
			}
			else if (region == 0x50) // (E)
			{
				DecompressZLibFromTable(gameNameStr, dlg, strROMPath, 0x00005148, 0x00012AE4 , 4, BANJOTOOIE, 0x00012AE4, 8, 4, 0);
				DecompressZLibFromTable(gameNameStr, dlg, strROMPath, 0x01E8DA70, 0x01E8E840 , 4, BANJOTOOIE, 0x01E8DA70, 0, 1, 0x10);
			}
			else if (region == 0x45) // (U)
			{
				bool inDevMove = dlg->m_devMode.GetCheck() == BST_CHECKED;
				if (inDevMove)
				{
					//I should make a version for fully decompressing for modding tools then one for all the stuff I actually edit to decrease the build time
					//Models
					DecompressZLibFromTable(gameNameStr, dlg, strROMPath, 0x68F8, 0x7320, 4, BANJOTOOIE, 0x12B24, 8, 4, 0);
				}
				dlg->m_progressBar.SetPos(10);
				//Map Setup Files
				DecompressZLibFromTable(gameNameStr, dlg, strROMPath, 0x7958, 0x7E58 , 4, BANJOTOOIE, 0x12B24, 8, 4, 0);
				dlg->m_progressBar.SetPos(15);
				//Text files
				DecompressZLibFromTable(gameNameStr, dlg, strROMPath, 0x8350, 0xC568, 4, BANJOTOOIE, 0x12B24, 8, 4, 0);
				dlg->m_progressBar.SetPos(25);
				
				if (inDevMove)
				{
					//Some Music
					DecompressZLibFromTable(gameNameStr, dlg, strROMPath, 0xC9B4, 0xCA00, 4, BANJOTOOIE, 0x12B24, 8, 4, 0);
				
					//Level Textures
					DecompressZLibFromTable(gameNameStr, dlg, strROMPath, 0xCD60, 0x11A20, 4, BANJOTOOIE, 0x12B24, 8, 4, 0);
				}
				int coreSize = 0;
				DecompressZLibAtPosition(gameNameStr, dlg, strROMPath, dlg->core1Start,BANJOTOOIE,coreSize);
				dlg->core2Start = dlg->core1Start + coreSize;
				DecompressZLibAtPosition(gameNameStr, dlg, strROMPath, dlg->core2Start,BANJOTOOIE);
				DecompressZLibAtPosition(gameNameStr, dlg, strROMPath, dlg->core3Start,BANJOTOOIE, coreSize);
				dlg->core4Start = dlg->core3Start + coreSize;
				DecompressZLibAtPosition(gameNameStr, dlg, strROMPath, dlg->core4Start,BANJOTOOIE);
				dlg->m_progressBar.SetPos(30);
				DecompressZLibFromTable(gameNameStr, dlg, strROMPath, dlg->syscallTableStart, dlg->syscallTableStart +0xDCC, 4, BANJOTOOIE, dlg->syscallTableStart, 0, 1, 0x10,true);
				dlg->m_progressBar.SetPos(35);

			}
			if (Randomize)
			{
				TooieRandoDlg* pDlg = (TooieRandoDlg*)pParam;
				pDlg->PostMessage(WM_USER + 1, 0, 0);
			}
			else
			{
				dlg->m_progressBar.SetPos(100);
			}

			return 0;
		}
	}
	catch (...)
	{
		if (GameBuffer != NULL)
		{
			delete [] GameBuffer;
			GameBuffer = NULL;
		}
	}
	ToUpdateProgressBar(dlg, 100, 100);
	dlg->decompressGamethread = NULL;
	return 0;
}

void TooieRandoDlg::OnBnClickedDecompressgame()
{
	Randomize = false;
	KillDecompressGameThread();
	// TODO: Add your control notification handler code here
	CString fileOpen;
	CFileDialog m_ldFile(TRUE, NULL, "Game.rom", OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, "ROM (*.v64;*.z64;*.rom;*.bin;*.zlb)|*.v64;*.z64;*.rom;*.bin;*.zlb|", this);
	int didRead = m_ldFile.DoModal();
	if ((didRead == IDCANCEL) || (m_ldFile.GetPathName() == ""))
		return;

	if (didRead == FALSE)
		return;

	fileCount = 0;

	for (int x = 0; x < m_list.GetItemCount(); x++)
	{
		delete ((ListUpdateStruct*)m_list.GetItemData(x));
	}

	m_list.DeleteAllItems();
	for ( int i = 5; i >= 0; i--)
     m_list.DeleteColumn (i);
	m_list.InsertColumn(0, "Address",LVCFMT_LEFT, 200);
	m_list.InsertColumn(1, "Uncompressed Size",LVCFMT_LEFT, 100);
	m_list.InsertColumn(2, "Compressed Size",LVCFMT_LEFT, 100);
	m_list.InsertColumn(3, "Type",LVCFMT_LEFT, 60);
	m_list.InsertColumn(4, "Path",LVCFMT_LEFT, 300);
	m_list.InsertColumn(5, "Internal Name",LVCFMT_LEFT, 100);
	

	m_list.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);



	CString gameNameStr = "Banjo-Tooie";

	CString filePathString = m_ldFile.GetPathName();

	this->strROMPath = filePathString;
	this->gameNameStr = gameNameStr;

	int size = GetSizeFile(this->strROMPath);
	m_progressBar.SetRange(0, 100);
	m_progressBar.SetPos(0);
	m_progressBar.ShowWindow(SW_SHOW);
	m_progress_description.ShowWindow(SW_SHOW);
	((CWnd*)GetDlgItem(IDC_PROGRESS_DESCRIPTION))->ShowWindow(SW_HIDE);
	killThread = false;
	lastSearchSpot = -1;
	decompressGamethread = AfxBeginThread(&TooieRandoDlg::DecompressGameThread, this);
 


	int zlibGame = GetZLibGameName(gameNameStr);
	m_injectButton.ShowWindow(SW_SHOW);
	m_saveROMButton.ShowWindow(SW_SHOW);


}

void TooieRandoDlg::WriteASCIIFile(CString filename, unsigned char* outputDecompressed, int fileSize, bool appendFile)
{
	FILE* outFile;
	if (!appendFile)
		outFile = fopen(filename, "w");
	else
		outFile = fopen(filename, "a");
	if (outFile != NULL)
	{
		for (int y = 0; y < fileSize; y++)
		{
			if (outputDecompressed != NULL)
				fprintf(outFile, "%02X", outputDecompressed[y]);
		}
		fprintf(outFile, "\n\n\n");
		for (int y = 0; y < fileSize; y++)
		{
			if (outputDecompressed != NULL)
				fprintf(outFile, "%c", outputDecompressed[y]);
		}
		fprintf(outFile, "\n\n\n");
	}
	fflush(outFile);
	fclose(outFile);
}

void TooieRandoDlg::WriteBinaryFile(CString filename, unsigned char* outputDecompressed, int fileSize, bool appendFile)
{
	FILE* outFile;
	if (!appendFile)
		outFile = fopen(filename, "wb");
	else
		outFile = fopen(filename, "ab");
	if (outFile != NULL)
	{
		for (int y = 0; y < fileSize; y++)
		{
			if (outputDecompressed != NULL)
				fwrite(&outputDecompressed[y], 1, 1, outFile);
		}
		fflush(outFile);
		fclose(outFile);
	}
}

void TooieRandoDlg::WriteResult(bool genTextFile, CString filename, unsigned char* outputDecompressed, int fileSize, bool appendFile)
{
	if (fileSize > 0)
	{
		WriteBinaryFile(filename, outputDecompressed, fileSize, appendFile);
		if (genTextFile)
		{
			WriteASCIIFile(filename + ".txt", outputDecompressed, fileSize, appendFile);
		}
	}
}

/// <summary>
/// Write the int of size into the given buffer starting at address
/// </summary>
/// <param name="Buffer"></param>
/// <param name="address"></param>
/// <param name="data"></param>
/// <param name="size"></param>
void TooieRandoDlg::WriteIntToBuffer(unsigned char* Buffer, int address, int data,int size)
{
	for (int i = 0; i < size; i++)
	{
		int value = data >> ((size - i - 1) * 8);
		Buffer[address + i] = value;
	}
}

void TooieRandoDlg::InjectFile(CString filePath, int index)
{
	ListUpdateStruct* listUpdateStruct = ((ListUpdateStruct*)m_list.GetItemData(index));

	unsigned long diff = 0xF000000;
	unsigned long nextTableAddress;
	if (listUpdateStruct->fileSizeCompressed > 0)
		diff = listUpdateStruct->fileSizeOriginal;
	if (index < (m_list.GetItemCount() - 1))
	{
		ListUpdateStruct* listUpdateStructNext = ((ListUpdateStruct*)m_list.GetItemData(index+1));
		//diff = listUpdateStructNext->address - listUpdateStruct->address;
		nextTableAddress = listUpdateStructNext->address;
	}

	unsigned long address = listUpdateStruct->address;

	CString gameNameStr;
	//m_gameselection.GetWindowText(gameNameStr);

	CString tempAddrStr;
	tempAddrStr.Format("/modified/%08X_MODIFIED.bin", address);

	int zlibGame = GetZLibGameName(gameNameStr);
	if (zlibGame != -1)
	{
		if (listUpdateStruct->type == "Uncompressed")
		{
			unsigned long outSize = GetSizeFile(filePath);
			if (outSize > 0)
			{
				if (outSize > diff)
				{
					CString sizeTempStr;
					sizeTempStr.Format("%08X is larger than %08X (next item), are you sure you want to replace?", outSize, diff);
					//int iResults = MessageBox(sizeTempStr, "Are you sure?", MB_YESNO | MB_ICONINFORMATION);
					//if (iResults == IDNO)
						//return;
				}

				FILE* inNew = fopen(filePath, "rb");
				if (inNew == NULL)
				{
					MessageBox("Error opening temporary file");
					return;
				}

				fread(&ROM[address], 1, outSize, inNew);
				
				fclose(inNew);
				
				listUpdateStruct->fileSizeCompressed = outSize;
				listUpdateStruct->tempLocation = static_cast<LPCTSTR>(directory + tempAddrStr);
			}
		}
		else if (listUpdateStruct->type == "MP3")
		{
			unsigned long outSize = GetSizeFile(filePath);
			if (outSize > 0)
			{
				if (outSize > diff)
				{
					CString sizeTempStr;
					sizeTempStr.Format("%08X is larger than %08X (next item), are you sure you want to replace?", outSize, diff);
					//int iResults = MessageBox(sizeTempStr, "Are you sure?", MB_YESNO | MB_ICONINFORMATION);
					//if (iResults == IDNO)
					//	return;
				}

				FILE* inNew = fopen(filePath, "rb");
				if (inNew == NULL)
				{
					MessageBox("Error opening temporary file");
					return;
				}

				fread(&ROM[address], 1, outSize, inNew);
				
				fclose(inNew);
				
				listUpdateStruct->fileSizeCompressed = outSize;
				listUpdateStruct->tempLocation = static_cast<LPCTSTR>(directory + tempAddrStr);
			}
		}
		else
		{
			GECompression compressed;
			compressed.SetPath(directory);
			compressed.SetGame(zlibGame);

			CString zlibInput = filePath;
			compressed.CompressGZipFile(zlibInput, (directory + tempAddrStr), false);

			unsigned long outSize = GetSizeFile((directory + tempAddrStr));
			if (outSize > 0)
			{
				int thisAddress = 0;
				int nextAddress = 0;
				if (index < (m_list.GetItemCount() - 1))
				{
					if ((zlibGame == BANJOTOOIE) && (address >= 0x5188) && (address < 0x11A24))
					{
						thisAddress = ((CharArrayToLong(&ROM[address]) >> 8) * 4) + 0x12B24;
						nextAddress = ((CharArrayToLong(&ROM[nextTableAddress]) >> 8) * 4) + 0x12B24;
					}
					if ((zlibGame == BANJOTOOIE) && (address >= syscallTableStart))
					{

						long value = CharArrayToLong(&ROM[address]);

						thisAddress = (value)+syscallTableStart + 0x10;
							nextAddress = CharArrayToLong(&ROM[nextTableAddress]) +syscallTableStart;
					}
					if (outSize > (nextAddress-thisAddress) && (nextAddress != 0 && thisAddress!=0))
					{
						CString sizeTempStr;
						sizeTempStr.Format("Injecting a file of %08X at %08X would intersect with %08X (next item), are you sure you want to replace? This file %s Next file %s", outSize, thisAddress , nextAddress, m_list.GetItemText(index,4), m_list.GetItemText(index+1, 4));
						int iResults = MessageBox(sizeTempStr, "Are you sure?", MB_YESNO | MB_ICONINFORMATION);
						if (iResults == IDNO)
							return;
					}
				}
				if (zlibGame == BANJOTOOIE)
				{
					if (listUpdateStruct->type.Find("Encrypted") != -1)
					{
						FILE* inFile = fopen((directory + tempAddrStr), "rb");
						if (inFile == NULL)
						{
							MessageBox("Cannot open BT file", "Error");
							return;
						}

						unsigned char* tempInputBuffer = new unsigned char[outSize];
						fread(tempInputBuffer, 1, outSize, inFile);
						fclose(inFile);

						DecryptBTFile(((listUpdateStruct->address - 0x5188) / 4), tempInputBuffer, tempInputBuffer, outSize);

						FILE* outFile = fopen((directory + tempAddrStr), "wb");
						if (outFile == NULL)
						{
							MessageBox("Cannot open encrypted BT file", "Error");
							return;
						}
						fwrite(tempInputBuffer, 1, outSize, outFile);
						fclose(outFile);

						delete [] tempInputBuffer;
					}

					int extraAAs = 0;
					if (outSize < diff)
					{
						extraAAs = (diff - outSize);
					}

					FILE* appendFile = fopen((directory + tempAddrStr), "ab");
					if (appendFile == NULL)
					{
						MessageBox("Cannot open BT file", "Error");
						return;
					}

					unsigned char aa = 0xAA;
					for (int x = outSize; x < diff; x++)
					{
						fwrite(&aa, 1, 1, appendFile);
					}
					fclose(appendFile);
				}

				FILE* inNew = fopen((directory + tempAddrStr), "rb");
				if (inNew == NULL)
				{
					MessageBox("Error opening temporary file");
					return;
				}

				if ((zlibGame == BANJOTOOIE) && (address >= 0x5188)  && (address < 0x11A24))
				{
					address = ((CharArrayToLong(&ROM[address]) >> 8) * 4) + 0x12B24;
					if(diff>outSize)
						fread(&ROM[address], 1, diff, inNew);
					else
						fread(&ROM[address], 1, outSize, inNew);
				}
				if ((zlibGame == BANJOTOOIE) && (address >= syscallTableStart)) 
				{
					//char message[256];
					//sprintf(message, "Original address: 0x%X\n", address);
					//MessageBox(message);
			        
					long value = CharArrayToLong(&ROM[address]);
					//sprintf(message, "Value from ROM: 0x%08lx\n", value);
					//MessageBox(message);

					address = (value) + syscallTableStart+0x10;
					//sprintf(message, "Transformed address: 0x%08lx\n", address);
					//MessageBox(message);
					if(diff>outSize)
						fread(&ROM[address], 1, diff, inNew);
					else
						fread(&ROM[address], 1, outSize, inNew);
				}
				else
				{
					fread(&ROM[address], 1, outSize, inNew);
				}
				fclose(inNew);
				
				listUpdateStruct->fileSizeCompressed = outSize;
				listUpdateStruct->tempLocation = static_cast<LPCTSTR>(directory + tempAddrStr);
			}
		}
	}
	else
	{
		MessageBox("Unsupported game, cannot compress");
		return;
	}

}
void TooieRandoDlg::OnBnClickedButton3()
{

	CString fileOpen;
	
	CFileDialog m_ldFile(TRUE, NULL, "binary.bin", NULL, "IN Binary to Inject(*.bin)|*.*|", this);
	int didRead = m_ldFile.DoModal();
	if ((didRead == IDCANCEL) || (m_ldFile.GetPathName() == ""))
		return;
	if (didRead == FALSE)
		return;

	int rowSel = m_list.GetSelectionMark();
	if (rowSel == -1)
		return;
	InjectFile(m_ldFile.GetPathName(),rowSel);
}

unsigned char TooieRandoDlg::ReturnASCIIChar(unsigned char asciiByte)
{
	if ((asciiByte >= 0x21) && (asciiByte < 0x7F))
		return asciiByte;
	else
		return 0x20;
}

void TooieRandoDlg::OnLvnItemchangedListdecompressedfiles(NMHDR *pNMHDR, LRESULT *pResult)
{
	*pResult = 0;
	// only when done
	if (decompressGamethread == NULL)
	{
		LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);
		int item = pNMLV->iItem;
		ListUpdateStruct* listUpdateStruct = ((ListUpdateStruct*)m_list.GetItemData(item));

		int size = GetSizeFile(listUpdateStruct->tempLocation);
		CString locationAddressStr;
		mFile.SetWindowText(listUpdateStruct->tempLocation);
		FILE* inFile = fopen(listUpdateStruct->tempLocation, "rb");
		
		if (inFile == NULL)
		{
			m_hexView.SetWindowText("!!!GEDECOMPRESSOR ERROR:File not found or error opening!!!");
			return;
		}
		unsigned char* buffer = new unsigned char[size];
		fread(buffer, 1, size, inFile);
		fclose(inFile);

		CString totalStr = "";
		if (size >= 0x10)
		{
			for (int x = 0; x < size; x+=0x10)
			{
				CString tempAddStr;
				tempAddStr.Format("%02X%02X%02X%02X%02X%02X%02X%02X%02X%02X%02X%02X%02X%02X%02X%02X %c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c\r\n", buffer[x], buffer[x+1], buffer[x+2], buffer[x+3], buffer[x+4], buffer[x+5], buffer[x+6], buffer[x+7], buffer[x+8], buffer[x+9], buffer[x+0xA], buffer[x+0xB], buffer[x+0xC], buffer[x+0xD], buffer[x+0xE], buffer[x+0xF], ReturnASCIIChar(buffer[x]), ReturnASCIIChar(buffer[x+1]), ReturnASCIIChar(buffer[x+2]), ReturnASCIIChar(buffer[x+3]), ReturnASCIIChar(buffer[x+4]), ReturnASCIIChar(buffer[x+5]), ReturnASCIIChar(buffer[x+6]), ReturnASCIIChar(buffer[x+7]), ReturnASCIIChar(buffer[x+8]), ReturnASCIIChar(buffer[x+9]), ReturnASCIIChar(buffer[x+0xA]), ReturnASCIIChar(buffer[x+0xB]), ReturnASCIIChar(buffer[x+0xC]), ReturnASCIIChar(buffer[x+0xD]), ReturnASCIIChar(buffer[x+0xE]), ReturnASCIIChar(buffer[x+0xF]));
				totalStr = totalStr + tempAddStr;
			}
		}

		int strL = totalStr.GetLength();
		if ((size % 0x10) != 0)
		{
			for (int x = (size - (size % 0x10)); x < size; x++)
			{
				CString tempAddStr;
				tempAddStr.Format("%02X", buffer[x]);
				totalStr = totalStr + tempAddStr;
			}
			totalStr += " ";
			for (int x = (size - (size % 0x10)); x < size; x++)
			{
				CString tempAddStr;
				tempAddStr.Format("%c", buffer[x]);
				totalStr = totalStr + tempAddStr;
			}
		}

		m_hexView.SetWindowText(totalStr);

		delete [] buffer;
	}
}



void TooieRandoDlg::KillDecompressGameThread()
{

	if (decompressGamethread != NULL)
	{
		try
		{
			killThread = true;
			/*Sleep(1000);
			if (decompressGamethread != NULL)
			{
				TerminateThread(decompressGamethread, 0);
			}*/
		}
		catch (...)
		{

		}
		//m_progressBar.ShowWindow(SW_HIDE);
		decompressGamethread = NULL;
	}
}

void TooieRandoDlg::OnBnClickedButtonsaverom()
{
	if ((ROMSize > 0) && (ROM != NULL))
	{
		CFileDialog m_svFile(FALSE, NULL, (romName + ".z64"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, "OUT ROM(*.v64;*.z64;*.rom;*.bin)|*.v64;*.z64;*.rom;*.bin|", this);

		int isFileOpened2 = m_svFile.DoModal();

		if (isFileOpened2 == IDCANCEL)
			return;

		if (m_svFile.GetFileName() == "")
			return;

		FILE* outFile = fopen(m_svFile.GetPathName(), "wb");
		if (outFile == NULL)
		{
			MessageBox("Cannot open output file");
			return;
		}
		fwrite(ROM, 1, ROMSize, outFile);

		fclose(outFile);

		CString RN64dir = m_svFile.GetPathName().Mid(0, (m_svFile.GetPathName().ReverseFind('\\')+1));
		CString RN64name = m_svFile.GetPathName().Mid((m_svFile.GetPathName().ReverseFind('\\')+1), (m_svFile.GetPathName().GetLength() - (m_svFile.GetPathName().ReverseFind('\\')+1)));

		if (RN64dir != directory)
			::CopyFile((directory + "rn64crc.exe"), (RN64dir + "rn64crc.exe"), false);

		CString originalDir;
		TCHAR buffer[MAX_PATH];
		::GetCurrentDirectory(MAX_PATH, buffer);
		originalDir = buffer;

		::SetCurrentDirectory(RN64dir);

		CString tempStr;
		tempStr.Format("rn64crc.exe -u \"%s\"", RN64name);
		hiddenExec(_T(tempStr.GetBuffer()), RN64dir);

		::SetCurrentDirectory(originalDir);

		AddSpoilerToLog("Final Rom Hash: " + HashFile(m_svFile.GetPathName().GetString()));
	}
}

BOOL TooieRandoDlg::hiddenExec (PTSTR pCmdLine, CString currentDirectory)
{
	int errorCode;
	return hiddenExec(pCmdLine, currentDirectory, errorCode);
};

BOOL TooieRandoDlg::hiddenExec (PTSTR pCmdLine, CString currentDirectory, int& errorCode)
{
	return hiddenExec(pCmdLine, currentDirectory, errorCode, 20000);
}

BOOL TooieRandoDlg::hiddenExec (PTSTR pCmdLine, CString currentDirectory, int& errorCode, int waitTime)
{
	errorCode = 0;
	::SetCurrentDirectory(currentDirectory);
   STARTUPINFO si;
   PROCESS_INFORMATION processInfo;
   ZeroMemory(&si, sizeof(si));
   si.cb           = sizeof(si);
   si.dwFlags      = STARTF_USESHOWWINDOW;
   si.wShowWindow  = SW_HIDE;
   ZeroMemory(&processInfo, sizeof(processInfo));


   if (currentDirectory.ReverseFind('\\') == (currentDirectory.GetLength()-1))
   {
		currentDirectory = currentDirectory.Mid(0, (currentDirectory.GetLength()-1));
   }

   /*return */CreateProcess(0, pCmdLine, 0, 0, FALSE, 0, 0, currentDirectory, &si, &processInfo);
   WaitForSingleObject(processInfo.hProcess, waitTime);
   DWORD exitCode;
   if (GetExitCodeProcess(processInfo.hProcess, &exitCode))
   {
	   errorCode = exitCode;
		if (exitCode == STILL_ACTIVE)
		{
			MessageBox("For some reason Process Failed", "Error");
			TerminateProcess(processInfo.hProcess, exitCode);
			return false;
		}
   }   
   return true;
}

void TooieRandoDlg::OnClose()
{
	if (ROM != NULL)
	{
		delete [] ROM;
		ROM = NULL;
	}

	for (int x = 0; x < m_list.GetItemCount(); x++)
	{
		delete ((ListUpdateStruct*)m_list.GetItemData(x));
	}

	CDialog::OnClose();
}

void TooieRandoDlg::OnBnClickedButtonsearch()
{
	int start = m_list.GetSelectionMark();
	if (m_list.GetSelectionMark() == -1)
	{
		if (m_list.GetItemCount() > 0)
			start = 0;
		else
			return;
	}

	if (lastSearchSpot == start)
	{
		start = lastSearchSpot + 1;
		if (lastSearchSpot >= m_list.GetItemCount())
			start = 0;
	}

	CString searchStr;
	mSearch.GetWindowText(searchStr);

	int searchLength = searchStr.GetLength();
	if (((searchLength % 2) != 0) && (searchLength > 0))
	{
		MessageBox("Must be multiple of 2 and > 0");
		return;
	}

	searchLength = searchLength / 2;

	unsigned char* search = new unsigned char[searchLength];
	for (int x = 0; x < searchLength; x++)
	{
		search[x] = StringToUnsignedChar(searchStr.Mid((x * 2), 2));
	}

	
	for (int x = start; x < m_list.GetItemCount(); x++)
	{
		ListUpdateStruct* list = ((ListUpdateStruct*)m_list.GetItemData(x));
		int size = GetSizeFile(list->tempLocation);
		if (searchLength >= size)
			continue;

		FILE* inFile = fopen(list->tempLocation, "rb");
		unsigned char* buffer = new unsigned char[size];
		fread(buffer, 1, size, inFile);
		fclose(inFile);

		for (int y = 0; y < (size - searchLength); y++)
		{
			bool match = true;
			for (int z = y; z < (y + searchLength); z++)
			{
				if (search[z - y] != buffer[z])
				{
					match = false;
					break;
				}

			}
			if (match)
			{
				m_list.SetItemState(x, LVIS_SELECTED, LVIS_SELECTED);
				m_list.SetItemState(x, LVIS_FOCUSED, LVIS_FOCUSED);
				CString tempStr;
				mFile.SetWindowText(list->tempLocation);
				delete [] buffer;
				delete [] search;
				lastSearchSpot = x;
				return;
			}
		}
		delete [] buffer;
	}

	delete [] search;
}

unsigned short TooieRandoDlg::StringToUnsignedShort(CString inString)
{
	int tempA = inString.GetLength();
	if (inString.GetLength() < 4)
	{
		CString tempStr = inString;
		inString = "";
		for (int x = 0; x < (4-tempStr.GetLength()); x++)
		{
			inString = inString + "0";
		}
		inString = inString + tempStr;
	}
	char* b;
	b = inString.GetBuffer(0);
	unsigned long tempLong = 0;
	for (int x = 0;x < 4; x++)
	{
		char tempChar = b[x];
		int hexInt = HexToInt(tempChar);
		tempLong = tempLong | hexInt<<((3-x)*4);
	}
	return tempLong;
}



void TooieRandoDlg::ReplaceFileDataAtAddress(int address, CString filepath,int size, unsigned char* buffer)
{
    char message[256];

	long fileSize = GetSizeFile(filepath);
	FILE* inFile = fopen(filepath,"rb+");
	if (inFile == NULL)
	{
        sprintf(message, "Invalid File Replace File Data at Address: %s\n", filepath.GetString());
		::MessageBox(NULL, message, "Error", NULL);
		return;
	}
	if (fileSize == 0)
	{
		fclose(inFile);
		return;
	}
	fseek(inFile,address,SEEK_SET);
	int readAmt = fwrite(buffer, 1, size, inFile);
	fclose(inFile);
	
	/*std::string dataOutput;
    for (size_t i = 0; i < size; ++i) {
        char byteStr[4];
        sprintf(byteStr, "%02X ", buffer[i]);
        dataOutput += byteStr;
    }*/
    //sprintf(message, "Data written to file: %s $%s at %X\n", dataOutput.c_str() , filepath.GetString(),address);
	//////OutputDebugString(_T(message));
}
int TooieRandoDlg::GetIntAtAddress(int address, CString filepath, int size)
{
	int output = 0;
	unsigned char *buffer = new unsigned char[size];
	GetFileDataAtAddress(address, filepath, size, buffer);
	for (int i = 0; i < size; i++)
	{
		output = output | buffer[i] << ((size - i - 1) * 8);
	}
	return output;
}
void TooieRandoDlg::GetFileDataAtAddress(int address, CString filepath,int size, unsigned char* buffer)
{
	CString filePath = strdup(filepath);
	long fileSize = GetSizeFile(filePath);
	FILE* inFile = fopen(filePath,"rb");
	if (inFile == NULL)
	{
		char message[256];
		sprintf(message, "Invalid File Get File At Address %X filepath %s\n", address, filePath);
		::MessageBox(NULL, message, "Error", NULL);
		return;
	}
	if (address > fileSize)
	{
		char message[256];
		sprintf(message, "Trying to get data outside of file size At Address %X filepath %s\n", address, filePath);
		::MessageBox(NULL, message, "Error", NULL);
		return;
	}
	if (fileSize == 0)
	{
		fclose(inFile);
		return;
	}
	fseek(inFile,address,SEEK_SET);

	int readAmt = fread(buffer, 1, size, inFile);
	fclose(inFile);
	
	std::string dataOutput;
    for (size_t i = 0; i < size; ++i) {
        char byteStr[4];
        sprintf(byteStr, "%02X ", buffer[i]);
        dataOutput += byteStr;
    }
	char message[256];
    sprintf(message, "Data read from file: %s\n", dataOutput.c_str());
	//::MessageBox(NULL, message, "Rom", NULL); //Print out data at address

}


/// <summary>
/// Replace the data starting at the given address in the file with the buffer
/// </summary>
/// <param name="address"></param>
/// <param name="filepath"></param>
/// <param name="oldsize">The size of data to remove</param>
/// <param name="newsize">The size of data to add</param>
/// <param name="buffer"></param>
void TooieRandoDlg::ReplaceFileDataAtAddressResize(int address, CString filepath,int oldsize, int newsize,unsigned char* buffer)
{
	char message[256];
	std::ifstream inputFile(filepath.GetString(), std::ios::binary);
	
	std::string FilePath = filepath.GetString();
	if (!inputFile.is_open()) {
		std::cerr << "Error opening file for readinf: " << filepath << std::endl;
		::MessageBox(NULL, ("Error opening file for readinf: " + FilePath).c_str(), "Error", NULL);
		return;
	}


	// Create a temporary file to write the modified data
    std::string tempFilePath = FilePath + ".tmp";
    std::ofstream tempFile(tempFilePath, std::ios::binary);
    if (!tempFile.is_open()) {
		::MessageBox(NULL, ("Error opening temporary file for writing: " + tempFilePath).c_str(), "Error", NULL);
		inputFile.close();
        return;
    }

	inputFile.seekg(0, SEEK_SET);
	if (address < 0) {
		::MessageBox(NULL, "Invalid address value!", "Error", NULL);
		return;
	}
	std::vector<char> oldbuffer(address);
	inputFile.read(oldbuffer.data(), address);
	tempFile.write(oldbuffer.data(), address);
	//Write the new data into place
	if(newsize != 0)
	tempFile.write((const char*)buffer, newsize); //Add the new data

	inputFile.seekg(address + oldsize, std::ios::beg);
	const size_t bufferSize = 4096; // Define a chunk size
	char chunk[bufferSize];

	// Read and write the remaining data
	while (inputFile.read(chunk, bufferSize) || inputFile.gcount() > 0) {
		tempFile.write(chunk, inputFile.gcount());
	}
	inputFile.close();
	tempFile.close();
	if (std::remove(filepath.GetString()) != 0) {
		::MessageBox(NULL, ("Error deleting the original file: " + std::string(filepath.GetString())).c_str(), "Error", NULL);
		return;
	}

	if (std::rename(tempFilePath.c_str(), filepath.GetString()) != 0) {
		::MessageBox(NULL,("Error renaming temporary file: " + tempFilePath + " to " + filepath.GetString()).c_str(),"Error",NULL);
	}
	//sprintf(message, "Data written to file: %s $%s at %X\n", dataOutput.c_str(), filepath.GetString(), address);
	//////OutputDebugString(_T(message));
}
//Source Object, Target Location
void TooieRandoDlg::ReplaceObject(int sourceObjectId, int targetObjectId)
{
	int sourceIndex = GetObjectFromID(sourceObjectId);
	int targetIndex = GetObjectFromID(targetObjectId);

	if (sourceIndex != -1 && targetIndex != -1)
	{
		RandomizedObject& sourceObject = RandomizedObjects[sourceIndex];

		RandomizedObject& targetObject = RandomizedObjects[targetIndex];

		AddSpoilerToLog("Object at "+ targetObject.LocationName + (targetObject.isLocationReal()?"":"(Junked Item)") + " Replaced with " + sourceObject.LocationName + "(" + (sourceObject.MoveName.empty() ? sourceObject.ItemTag : sourceObject.MoveName) + ")\n");

		//Check if we have an associated offset which should only exist for nonvirtual objects
		if (!targetObject.isVirtualObject())
		{
			CString newFileLocation = m_list.GetItemText(targetObject.FileIndex, 4);

			Prop newProp(sourceObject.Data);

			newProp.position[0] = targetObject.Data.position[0];
			newProp.position[1] = targetObject.Data.position[1];
			newProp.position[2] = targetObject.Data.position[2];
			newProp.unk10 = targetObject.Data.unk10;
			newProp.unk12 = targetObject.Data.unk12;
			std::vector<unsigned char> buffer(newProp.OutputData());

			ReplaceFileDataAtAddress(targetObject.AssociatedOffset, newFileLocation, 0x14, &(buffer[0]));
			InjectFile(newFileLocation, targetObject.FileIndex);
		}
	}
}

//Returns the index in RandomizedObject that points to the Randomized Object
int TooieRandoDlg::GetObjectFromID(int objectID)
{
	auto findObject = [objectID](RandomizedObject& object) {return object.RandoObjectID == objectID; };
	auto it = std::find_if(RandomizedObjects.begin(), RandomizedObjects.end(), findObject);
	if (it != RandomizedObjects.end())
		return it - RandomizedObjects.begin();
	else
		return -1;
}

//Returns the index in MoveObject that points to the Move Object
int TooieRandoDlg::GetMoveFromID(int moveID)
{
	auto findObject = [moveID](MoveObject& object) {return object.MoveID == moveID; };
	auto it = std::find_if(MoveObjects.begin(), MoveObjects.end(), findObject);
	if (it != MoveObjects.end())
		return it - MoveObjects.begin();
	else
		return -1;
}

int TooieRandoDlg::FindItemInListCtrl(CListCtrl& listCtrl, const CString& searchText, int columnIndex) {
    int itemCount = listCtrl.GetItemCount();

	char message[256];
	sprintf(message, "Item Count: %X Search Text %s column index %X\n", itemCount, searchText, columnIndex);
	////OutputDebugString(_T(message));

    for (int i = 0; i < itemCount; ++i) {
        CString itemText = listCtrl.GetItemText(i, columnIndex); // Get text from the first column
        if (itemText.CompareNoCase(searchText) == 0) { // Compare case-insensitive
			sprintf(message, "Found Item at index %X\n", i);
			////OutputDebugString(_T(message));
			return i; // Item found, return index
        }
    }
	sprintf(message, "Item not found\n");
	OutputDebugString(_T(message));
    return -1; // Item not found
}

void TooieRandoDlg::LoadElements()
{
    //LoadMoves(true);
	m_progressBar.SetPos(40);
	m_progress_description.SetWindowText("Loading Script Elements");
    LoadScriptEdits();
	m_progressBar.SetPos(44);
	m_progress_description.SetWindowText("Loading Object Data");

    LoadObjects(true);
	m_progressBar.SetPos(46);
	m_progress_description.SetWindowText("Loading Entrance Data");

	LoadEntrances();
	m_progressBar.SetPos(48);

	LoadTrickKeys();
	m_progressBar.SetPos(49);


}

int TooieRandoDlg::GetScriptIndex(CString scriptId)//Used for retreiving index of a script in the main table based on the position in the syscall table
{
	if (files.find(scriptId) == files.end())
	{
		return -1;
	}
	
	return files[scriptId].first;
}

CString TooieRandoDlg::GetScriptString(CString scriptId)//Used for retreiving index of a script in the main table based on the position in the syscall table
{
	char* endPtr;
	int scriptAddress = strtol(scriptId, &endPtr, 16) + syscallTableStart;
	char hexString[9];
	snprintf(hexString, sizeof(hexString), "%08X", scriptAddress);
	return hexString;
}

int TooieRandoDlg::GetAssetIndex(CString assetAddress)//Used for retreiving index of an asset in the main table based on the Address in the left column
{
	if (files.find(assetAddress) == files.end())
	{
		return -1;
	}

	return files[assetAddress].first;
}

void TooieRandoDlg::LoadObjects(bool extractFromFiles)
{
    RandomizedObjects.clear();
    RewardObjects.clear();
    std::ifstream myfile(RandomizerAddressesFile);
    std::string line;
    try {
        if (!myfile.is_open()) {

            throw std::runtime_error("Error: Could not open the file 'RandomizerAddresses.txt'.");
        }
    }
    catch (const std::exception& ex) {
        ::MessageBox(NULL, ex.what(), "Error", NULL);
        return;
    }

	myfile.clear();
    myfile.seekg(0);

    if (myfile.peek() == std::ifstream::traits_type::eof()) {
        ::MessageBox(NULL, "Error: The file is empty.", "Error", NULL);
        return;
    }

    myfile.clear();
    myfile.seekg(0);
    bool isJustScript = false; //Whether the next line should be treated as a new object or another script to add
    while (std::getline(myfile, line)) // Read each line from the file
    {
		char* endPtr = nullptr;
		//Deserialize all the simple data
		RandomizedObject newObject;
		newObject.Deserialize(line);
		int flag = (newObject.PropId == Prop_CUSTOM_MOVE_ITEM) ? 
			newObject.Data.unk6_7 : newObject.Data.FlagOrRotation;

		//Get the file data
		std::string AssociatedScript = GetStringAfterTag(line, "AssociatedScript:", ",");
		int scriptIndex = AssociatedScript.size() > 0 ? GetScriptIndex(AssociatedScript.c_str()) : -1; //If the associated script is actually defined as something find the index otherwise set to -1 meaning does not have any associated script

		std::string ScriptRewardIndex = GetStringAfterTag(line, "ScriptRewardIndex:", ",");
		int scriptRewardIndex = !ScriptRewardIndex.empty() ? strtol(ScriptRewardIndex.c_str(), &endPtr, 16) : -1; //If there is a script reward index

        bool shouldRandomize = true;

		if (!newObject.Randomized)
			shouldRandomize = false;
		
		if (line[0] == '*')//Used if this line only contains a script associated with the previous object
        {
            isJustScript = true;
			std::string AdditionalScript = GetStringAfterTag(line, "AdditionalScript:", ",");
			char* endPtr;
			if (extractFromFiles)
			{
				int addScriptIndex = AdditionalScript.size() > 0 ? GetScriptIndex(AdditionalScript.c_str()) : -1;
				if (addScriptIndex != -1)
				{
					RewardObjects.back().associatedScripts.push_back(addScriptIndex);
				}
			}
			continue;
			
        }

        else if (line[0] == '/') //Used to disregard a line entirely
            continue;

		if (extractFromFiles)
		{
			std::string mapIDStr = GetStringAfterTag(line, "MapID:", ",");
			if (files.find(mapIDStr.c_str()) == files.end())
			{
				return;
			}
			CString originalFileLocation = files[mapIDStr.c_str()].second;
			Prop tempProp{};
			
			//Checks if we have already assigned an object id which is only done for virtual objects
			if(newObject.PropId==-1) //If the object physically exists in the map file
			{
				std::vector<unsigned char> buffer(0x14, 0);

				GetFileDataAtAddress(newObject.AssociatedOffset, originalFileLocation, 0x14, &buffer[0]);
				tempProp.InputData(buffer);
				newObject.PropId = tempProp.ItemID;
				flag = tempProp.FlagOrRotation;
				newObject.Data = tempProp;
			}
			newObject.FileIndex = files[mapIDStr.c_str()].first;
		}

		newObject.LevelIndex = GetLevelIndexFromMapId(newObject.MapID);

		if (flag != -1 && (newObject.ItemTag == "Glowbo"|| newObject.ItemTag == "Mega Glowbo"))
		{
			std::string flagCorrelation;
			std::map<int, CollectableId> flagsToMagic={ 
				{1,Collect_Summon}, //MT Mum
				{2,Collect_Stony}, //MT Hum
				{3,Collect_Levitate}, //GGM Mum
				{4,Collect_Detonator}, ///GGM Hum
				{5,Collect_Power}, //WW Mum
				{6,Collect_Van}, //WW Hum
				{7,Collect_Oxygenate}, //JRL Mum
				{8,Collect_Submarine}, //JRL Hum
				{9,Collect_Enlarge}, //TDL Mum
				{0xA,Collect_TRex}, //TDL Hum
				{0xB,Collect_EMP}, //GI Mum
				{0xC,Collect_Washing_Machine}, //GI Hum
				{0xD,Collect_Life_Force}, //HFP Mum
				{0xE,Collect_Snowball}, //HFP Hum
				{0xF,Collect_Rain_Dance}, //CCL Mum
				{0x10,Collect_Bee}, //CCL Hum
				{0x11,Collect_Heal}, //IOH Mum
				{0x12,Collect_Dragon_Kazooie} //IOH Hum
				 };
			newObject.collectableId = flagsToMagic[flag];
		}
		else
			newObject.collectableId = GetCollectibleFromName(newObject.ItemTag).Id;

		RandomizedObjects.push_back(newObject);
			
		if (extractFromFiles && CanBeReward(newObject.PropId))//Whether the object matches one of the potential reward Objects
		{
			RewardObject reward = RewardObject(newObject.RandoObjectID, newObject.PropId, flag);
			int spawnFlag = GetReward(reward.itemType, reward.itemId);
			
			
			reward.shouldRandomize = shouldRandomize;
			if (scriptIndex != -1)
			{
				reward.itemIndex = scriptRewardIndex;

				CString newFileLocation = m_list.GetItemText(scriptIndex, 4);
				reward.associatedScripts.push_back(scriptIndex);
			}
			if (spawnFlag != 0)
			{
				reward.hasFlag = true;
			}
			if(reward.associatedScripts.size() > 0)
			{
				RandomizedObjects.back().IsSpawnLocation = true;
			}
			
			RewardObjects.push_back(reward);
			RandomizedObjects.back().RewardObjectIndex = RewardObjects.size() - 1;
		}
		else
		{
			//This is mostly so they are filtered in the planned item menu
			if (!AssociatedScript.empty())
			{
				RandomizedObjects.back().IsSpawnLocation = true;
			}
		}
        if (shouldRandomize)
            PlaceObjectIntoLevelGroup(newObject.MapID, RandomizedObjects.back());
    }
    myfile.close();
	return;
}

void TooieRandoDlg::PlaceObjectIntoLevelGroup(int mapID, RandomizedObject& object)
{
    char message[256];
    int levelIndex = GetLevelIndexFromMapId(mapID);
	if (levelIndex != -1)
	{
		levelObjects[levelIndex].push_back(object.RandoObjectID);
	}
	else
	{
        sprintf(message, "Could not find associated Level %s\n", mapID);
        ::MessageBox(NULL, message, "Rom", NULL);
    }
}


void TooieRandoDlg::RandomizeObjects(LogicHandler::AccessibleThings state)
{
	char message[256];
	int rewardIndex = 1;

    int size = RandomizedObjects.size();
    std::vector<int> source, target;

	

    for (int i = 0; i < RandomizedObjects.size(); ++i) {
        source.push_back(RandomizedObjects[i].RandoObjectID);
        target.push_back(RandomizedObjects[i].RandoObjectID);
    }
	rewardAssociations.clear();
	//Setup all objects assigned during logic calculation
	for (int i = 0; i < state.SetItems.size(); i++)
	{
		int sourceObject = std::get<1>(state.SetItems[i]);
		int location = std::get<0>(state.SetItems[i]);

		int sourceIndex = GetObjectFromID(sourceObject);
		int locationIndex = GetObjectFromID(location);

		//Replaces the object within the map file only
		ReplaceObject(sourceObject, location);
		FinalRandomizedSet.push_back(std::make_pair(sourceObject, location));

		//Replace reward objects with ones that can be spawned
		if (RandomizedObjects[locationIndex].RewardObjectIndex != -1 && RewardObjects[RandomizedObjects[locationIndex].RewardObjectIndex].associatedScripts.size() != 0) 
		{

			int sourceRewardIndex = RandomizedObjects[sourceIndex].RewardObjectIndex;//The index of the reward object associated with the source object
			int locationRewardIndex = RandomizedObjects[locationIndex].RewardObjectIndex;//The index of the reward object associated with the location object
			int rewardFlagIndex;
			
			//Check if the targeted location uses a spawn flag
			if (RewardObjects[RandomizedObjects[locationIndex].RewardObjectIndex].hasFlag)
			{
				rewardFlagIndex = rewardIndex;
				//OutputDebugString(_T((RandomizedObjects[locationIndex].LocationName+" Incremented Reward Index "+std::to_string(rewardIndex) + " Logic\n").c_str()));
				rewardIndex++;
				rewardAssociations[RandomizedObjects[locationIndex].RandoObjectID] = RewardObjects[sourceRewardIndex].getRewardFlag(rewardFlagIndex);

				SetReward(RewardObjects[sourceRewardIndex].itemType, RewardObjects[sourceRewardIndex].itemId, rewardFlagIndex);
			}
			//Ability Givers need to be handled differently
			if (RandomizedObjects[locationIndex].Ability !=-1)
			{
				SetupMoveData(sourceObject, location);
			}
			else
			{
				SetRewardScript(locationRewardIndex, GetCollectibleFromCollectibleId(RandomizedObjects[sourceIndex].collectableId), RewardObjects[sourceRewardIndex].itemId);
			}
		}

		LogicHandler::DebugPrint("Source Removed: "+ IntToHexString(sourceObject));
		LogicHandler::DebugPrint("Location Removed: " + IntToHexString(location));

		auto sourceit = std::find(source.begin(), source.end(), sourceObject);
		auto targetit = std::find(target.begin(), target.end(), location);
		if (sourceit != source.end())
		{
			source.erase(sourceit);
		}
		else
		{
			CString msg;
			msg.Format(_T("Source object %x could not be found in source vector"), sourceObject);
			AfxMessageBox(msg);
			return;
		}
		if (targetit != target.end())
		{
			target.erase(targetit);
		}
		else
		{
			CString msg;
			msg.Format(_T("Target object %x could not be found in target vector"), location);
			AfxMessageBox(msg);
			return;
		}
	}

	std::vector<int> levels = state.GetLevels();
	for (int i = 0; i < levels.size(); i++)
	{
		int levelInt = levels[i];
	}

	AddSpoilerToLog("End Logic Items\n");
	AddSpoilerToLog("Objects Not Randomized Items\n");

	//All non randomized objects encountered in the logic should be setup correctly in the logic handler
	//This is supposed to handle all of the non randomized objects before the level object and final shuffle
	bool doNotRandomize = false;
	set<int> NoRandoObjectIds = GetIdsFromNameSelection(GetVectorFromString(GetOption("ObjectsNotRandomized").currentValue.GetString(), ","));
	for (int i = 0; i < size; ++i) 
	{

		auto targetit = std::find(target.begin(), target.end(), RandomizedObjects[i].RandoObjectID);
		if (targetit == target.end()) //Check if this object has already been randomized
		{
			sprintf(message, "Location already Randomized %i\n", i);
			////OutputDebugString(_T(message));
			continue;
		}
		bool doNotRandomize = !RandomizedObjects[i].Randomized; //Used to say whether this object should be randomized
		
		//Check if the given object should not be randomized
		bool foundNoRando = NoRandoObjectIds.find(RandomizedObjects[i].PropId) != NoRandoObjectIds.end();
		
		//If this can be randomized skip setting it up
		if (!doNotRandomize && !foundNoRando)
		{
			continue;
		}
		
		if (RandomizedObjects[i].RewardObjectIndex != -1 && RewardObjects[RandomizedObjects[i].RewardObjectIndex].hasFlag)
		{
			int rewardFlagIndex;
			rewardFlagIndex = rewardIndex;
			//OutputDebugString(_T((RandomizedObjects[i].LocationName + " Incremented Reward Index " + std::to_string(rewardIndex) + "Non Randomized \n").c_str()));
			rewardIndex++;
			rewardAssociations[RandomizedObjects[i].RandoObjectID] = RewardObjects[RandomizedObjects[i].RewardObjectIndex].getRewardFlag(rewardFlagIndex);
			SetReward(RewardObjects[RandomizedObjects[i].RewardObjectIndex].itemType, RewardObjects[RandomizedObjects[i].RewardObjectIndex].itemId, rewardFlagIndex);
		}
		FinalRandomizedSet.push_back(std::make_pair(RandomizedObjects[i].RandoObjectID, RandomizedObjects[i].RandoObjectID));

		AddSpoilerToLog(RandomizedObjects[i].LocationName + " Not Randomized\n");
		auto sourceit = std::find(source.begin(), source.end(), RandomizedObjects[i].RandoObjectID);
		source.erase(sourceit);
		target.erase(targetit);
	}
	
	AddSpoilerToLog("Reward Objects Shuffle\n");

	//When randomizing rewards we use a location first approach of looking for suitable objects to place at the reward location
	for (int i = 0; i < size; ++i) 
	{
        auto targetit = std::find(target.begin(), target.end(), RandomizedObjects[i].RandoObjectID);
		if (targetit == target.end()) //Check if this object has already been randomized
		{
			continue;
		}

        bool alreadyRandomized = false;
		//Replace reward objects with ones that can be spawned
        if (RandomizedObjects[i].RewardObjectIndex != -1 && RandomizedObjects[i].isLocationNormal() == false) 
        {
			int replacementIndex = FindUnusedRewardObject(source);
            if (replacementIndex != -1)
            {
				auto newSourceit = std::find(source.begin(), source.end(), RewardObjects[replacementIndex].associatedRandoObjectID);

				//Check if this object has a physical location in a map file
				if (!RandomizedObjects[i].isVirtualObject())
				{
					ReplaceObject(RewardObjects[replacementIndex].associatedRandoObjectID, RandomizedObjects[i].RandoObjectID);
					FinalRandomizedSet.push_back(std::make_pair(RewardObjects[replacementIndex].associatedRandoObjectID,RandomizedObjects[i].RandoObjectID));
				}
				else
				{
					int sourceIndex = GetObjectFromID(RewardObjects[replacementIndex].associatedRandoObjectID);
					AddSpoilerToLog("Virtual Object at " + RandomizedObjects[i].LocationName + " Replaced with " + RandomizedObjects[sourceIndex].LocationName +" (" + (RandomizedObjects[sourceIndex].MoveName.empty() ? RandomizedObjects[sourceIndex].ItemTag : RandomizedObjects[sourceIndex].MoveName) + ") \n");
					FinalRandomizedSet.push_back(std::make_pair(RandomizedObjects[sourceIndex].RandoObjectID, RandomizedObjects[i].RandoObjectID));
				}
				int rewardFlagIndex;
				
				if (RewardObjects[RandomizedObjects[i].RewardObjectIndex].hasFlag)
				{

					rewardFlagIndex = rewardIndex;
					rewardIndex++;
					rewardAssociations[RandomizedObjects[i].RandoObjectID] = RewardObjects[replacementIndex].getRewardFlag(rewardFlagIndex);

					SetReward(RewardObjects[replacementIndex].itemType, RewardObjects[replacementIndex].itemId, rewardFlagIndex);
				}
				//If this location originally gave an ability
				if (RandomizedObjects[i].Ability != -1)
				{
					SetupMoveData(RewardObjects[replacementIndex].associatedRandoObjectID, RandomizedObjects[i].RandoObjectID);
				}
				else
				{
					SetRewardScript(RandomizedObjects[i].RewardObjectIndex, GetCollectibleFromPropId((PropId)RewardObjects[replacementIndex].propId), RewardObjects[replacementIndex].itemId);
				}
				
                source.erase(newSourceit);
                auto replacementit = std::find(target.begin(), target.end(), RandomizedObjects[i].RandoObjectID);
                target.erase(replacementit);
                alreadyRandomized = true;
                continue;
            }
            if (alreadyRandomized == true)
                continue;
        }
    }
	AddSpoilerToLog("Level Objects Shuffle\n");

	//Starting from a level object look for locations in that level to randomize to
    for (int i = 0; i < size; ++i) {
        auto sourceit = std::find(source.begin(), source.end(), RandomizedObjects[i].RandoObjectID);

        if (sourceit == source.end()) //Check if this object has already been randomized
            continue;

		//TODO: Reimplement Level Objects on the logic charting side disabled everything but the notes
		vector<int> LevelObjectIds;
		LevelObjectIds.push_back(Prop_Note); //Always add notes
		LevelObjectIds.push_back(Prop_Treble_Clef);
        bool alreadyRandomized = false;
		//Level Objects are randomized by looking for a location within their original level that is valid this occurs after the rewards so that objects that cannot be rewards cannot find a reward location as they have already been used
        //Id/String combos in this vector are kept in their original level
		{ 
			auto it = std::find(LevelObjectIds.begin(), LevelObjectIds.end(), RandomizedObjects[i].PropId);
			if (it != LevelObjectIds.end())
			{
				int levelIndex = RandomizedObjects[i].LevelIndex;
				int locationId = FindFreeLocationInLevel(target, levelIndex);
				ReplaceObject(RandomizedObjects[i].RandoObjectID, locationId);
				FinalRandomizedSet.push_back(std::make_pair(RandomizedObjects[i].RandoObjectID, locationId));

				auto replacementit = std::find(target.begin(), target.end(), locationId);
				source.erase(sourceit);
				target.erase(replacementit);
				alreadyRandomized = true;
			}
		}
        if (alreadyRandomized)
            continue;
    }




	AddSpoilerToLog("Final Leftover Shuffle\n");

    
    if (source.size() == target.size())
	{
        std::shuffle(source.begin(), source.end(), generator);
        std::shuffle(target.begin(), target.end(),generator);
        for (int i = 0; i < source.size(); ++i) {
			ReplaceObject(source[i], target[i]);
			FinalRandomizedSet.push_back(std::make_pair(source[i], target[i]));
        }
    }
    else
    {
        char message[256];
        sprintf(message, "Source and Replacement uneven sized");
       ::MessageBox(NULL, message, "Rom", NULL); //Print out data at address
    }
	

	//TODO: Inject GOAL FLAGS into sujiggy
	//"00000D40"
	std::vector<int> goalFlags = {};

	OptionData endGoalsOption = GetOption("EndGoals");
	if (endGoalsOption.flags.size() != endGoalsOption.possibleSelections.size())
	{
		::MessageBox(NULL, "Option Error End Goals does not have corresponding goal ints setup", "Error", NULL);
		return;
	}
	for (int i = 0; i < endGoalsOption.flags.size(); i++)
	{
		std::string currentOptionValue(endGoalsOption.currentValue);
		if (currentOptionValue.find(endGoalsOption.possibleSelections[i]) == std::string::npos)
		{
			continue;
		}

		//If the int is positive treat it as a normal flag
		if (endGoalsOption.flags[i] > 0)
		{
			goalFlags.push_back(endGoalsOption.flags[i]);
		}
		else //Treat it as an object id
		{
			int objInd = GetObjectFromID(-endGoalsOption.flags[i]);
			if (objInd == -1 || RandomizedObjects[objInd].RewardObjectIndex == -1 || rewardAssociations.count(-endGoalsOption.flags[i]) == 0)
			{
				::MessageBox(NULL, "Option Error Attempted to Find a Goal Object that does not exist or is invalid", "Error", NULL);
				return;
			}
			else
			{
				goalFlags.push_back(rewardAssociations[-endGoalsOption.flags[i]]);
			}
		}
	}

	OptionData option = GetOption("MinimumGoals");
	int MinimumGoals = 1;
	if(option.optionName != "")
		MinimumGoals = option.active ? option.GetCurrentValueInt() : option.GetDefaultValueInt();
	if (MinimumGoals > goalFlags.size())
	{
		MinimumGoals = goalFlags.size();
	}
	else if (MinimumGoals == 0)
	{
		MinimumGoals = 1;
	}

	if (goalFlags.size() == 0) //If we dont have any goal flags fall back on hag1jiggy
	{
		goalFlags.push_back(0x39B);;
	}

	//Get the path to the sujiggy script
	CString gameStartFileLocation = files["sujiggy"].second;
	std::vector<unsigned char> buffer;
	buffer.push_back(MinimumGoals);
	ReplaceFileDataAtAddress(0x32B, gameStartFileLocation, 1, &buffer[0]);
	//A70 is the address of the goalflags array relative to the code start so if the sujiggy size changes this will break
	int flagSize = 0x0A70 + goalFlags.size() * 2;
	buffer.clear();

	buffer.push_back(flagSize >> 8);
	buffer.push_back(flagSize);
	ReplaceFileDataAtAddress(0x34E, gameStartFileLocation, 2, &buffer[0]);

	for (int i = 0; i < goalFlags.size() && i<20; i++)
	{
		buffer.clear();
		buffer.push_back(goalFlags[i] >> 8);
		buffer.push_back(goalFlags[i]);
		ReplaceFileDataAtAddress(0xB80 + i*2 , gameStartFileLocation, 2, &buffer[0]);
	}
	InjectFile(gameStartFileLocation, files["sujiggy"].first);
}

int GetTypeFromName(std::string itemTag)
{
	if (itemTag == "White Jinjo" ||
		itemTag == "Orange Jinjo" ||
		itemTag == "Yellow Jinjo" ||
		itemTag == "Brown Jinjo" ||
		itemTag == "Green Jinjo" ||
		itemTag == "Red Jinjo" ||
		itemTag == "Blue Jinjo" ||
		itemTag == "Purple Jinjo" ||
		itemTag == "Black Jinjo")
	{
		return 0;
	}
	if (itemTag == "Jiggy")
	{
		return 1;
	}
	if (itemTag == "Honeycomb")
	{
		return 2;
	}
	if (itemTag == "Glowbo")
	{
		return 3;
	}
	if (itemTag == "Ticket")
	{
		return 8;
	}
	if (itemTag == "Doubloon")
	{
		return 7;
	}
	if (itemTag == "Move Item")
	{
		return 9;
	}
	if (itemTag == "Note")
	{
		return 6;
	}
	return -1;
}

std::set<int> TooieRandoDlg::GetIdsFromNameSelection(std::vector<std::string> names)
{
	std::set<int> returnIds;
	for (int ObjectTypeIndex = 0; ObjectTypeIndex < names.size(); ObjectTypeIndex++) //There is a possiblity that using just the object id could cause an issue if an object ends up having one of these within its data somewhere but I'm just gonna hope it wont and go from there
	{
		if (names[ObjectTypeIndex] == ("Notes"))
		{
			returnIds.insert(Prop_Note);
			returnIds.insert(Prop_Treble_Clef);
		}
		if (names[ObjectTypeIndex] == ("Jiggy"))
		{
			returnIds.insert(Prop_Jiggy);
		}
		if (names[ObjectTypeIndex] == ("Doubloon"))
		{
			returnIds.insert(Prop_Doubloon);
		}
		if (names[ObjectTypeIndex] == ("Jinjo"))
		{
			returnIds.insert(Prop_Jinjo);
		}
		if (names[ObjectTypeIndex] == ("Glowbo"))
		{
			returnIds.insert(Prop_Glowbo);
			returnIds.insert(Prop_MegaGlowbo);
		}
		if (names[ObjectTypeIndex] == ("Honeycomb"))
		{
			returnIds.insert(Prop_Honeycomb);
		}
		if (names[ObjectTypeIndex] == ("Cheato Page"))
		{
			returnIds.insert(Prop_CheatoPage);
		}
		if (names[ObjectTypeIndex] == ("Jade Totem"))
		{
			returnIds.insert(Prop_JadeTotem);
		}
		if (names[ObjectTypeIndex] == ("Ticket"))
		{
			returnIds.insert(Prop_Ticket);
		}
		if (names[ObjectTypeIndex] == ("Eggs"))
		{
			returnIds.insert(Prop_EggNest);
			returnIds.insert(Prop_Blue_Eggs);
			returnIds.insert(Prop_Fire_Eggs);
			returnIds.insert(Prop_Ice_Eggs);
			returnIds.insert(Prop_Grenade_Eggs);
			returnIds.insert(Prop_Clockwork_Eggs);
			returnIds.insert(Prop_Prox_Eggs);
			returnIds.insert(Prop_Gold_Eggs);
		}
		if (names[ObjectTypeIndex] == ("Feathers"))
		{
			returnIds.insert(Prop_FeatherNest);
			returnIds.insert(Prop_Gold_Feather);
			returnIds.insert(Prop_Red_Feather);
		}
		if (names[ObjectTypeIndex] == ("Honey"))
		{
			returnIds.insert(Prop_Honey);
		}
		if (names[ObjectTypeIndex] == ("Hive"))
		{
			returnIds.insert(Prop_BeeHive);
		}
		if (names[ObjectTypeIndex] == ("Moves"))
		{
			returnIds.insert(Prop_CUSTOM_MOVE_ITEM);
		}
		if (names[ObjectTypeIndex] == ("Misc")) //Stuff like the fish
		{
			returnIds.insert(Prop_BoggyFish);
		}
	}
	return returnIds;
}
void TooieRandoDlg::ReRandomize()
{
	stopNow = false;
	AfxBeginThread(RandomizationThread, this);
}
void TooieRandoDlg::RandomizeElements()
{
	FinalRandomizedSet.clear();
	m_progress_description.SetWindowText("Creating Copy of Move Item Script");
	//Create the Temp File for any Move Items that may become spawnable
	CreateTempFile(files["chjigsawdance"].second);
	m_progress_description.SetWindowText("Clearing Rewards");
	ClearRewards();
	SaveSeedToFile();
	m_progressBar.SetPos(60);
	m_progress_description.SetWindowText("Loading Logic");

	LogicGroup::LoadLogicGroupsFromFile(LogicGroups, (LogicFilePaths[LogicSelector.GetItemData(LogicSelector.GetCurSel())]).Path.c_str());

	int startingLogicGroup = (LogicFilePaths[LogicSelector.GetCurSel()].StartGroup);

	/// <summary>
	/// All of the LogicGroups that have already been recognized as accessible
	/// </summary>
	std::set<int> lookedAtLogicGroups;

	/// <summary>
	/// All of the dependents of added logic groups that did not fulfill the requirements
	/// </summary>
	std::set<int> nextLogicGroups;

	std::set<int> viableLogicGroups;

	m_progress_description.SetWindowText("Logic Handler Setup");

	LogicHandler newLogicHandler = LogicHandler();
	std::unordered_map<int, RandomizedObject> objectMap;
	if (!newLogicHandler.alreadySetup)
	{
		
		for (const RandomizedObject& obj : RandomizedObjects)
		{
			if (obj.thisCanBeReward())
			{
				newLogicHandler.allSpawnableObjects.insert(obj.RandoObjectID);
			}
			newLogicHandler.objectsList[obj.RandoObjectID] = obj;
			//Sort all of the normal levelObjects into maps
			if (obj.isLocationNormal())
			{
				newLogicHandler.normalLevelObjectsMapAll[obj.LevelIndex].insert(obj.RandoObjectID);
				newLogicHandler.normalAll.insert(obj.RandoObjectID);
			}
			newLogicHandler.levelObjectsMapAll[obj.LevelIndex].insert(obj.RandoObjectID);
			newLogicHandler.allObjects.insert(obj.RandoObjectID);
			//Map of the Abilties to the RandoObjectID that contains them
			if (obj.Ability != -1)
				newLogicHandler.AbilityItems[obj.Ability] = obj.RandoObjectID;

		}
		//Go through all of our entrances and put them into their shuffle groups
		for (const Entrance& obj : Entrances) 
		{
			newLogicHandler.EntranceList[obj.EntranceID] = obj;
			if (obj.shuffleGroup != -1)
				newLogicHandler.shuffleGroups[obj.shuffleGroup].push_back(obj.EntranceID);
		}

		for (const auto& obj : LogicGroups)
		{
			if (obj.second.AssociatedWarp != -1)
				newLogicHandler.entranceAssociations[obj.second.AssociatedWarp] = obj.first;
		}
	}
	newLogicHandler.alreadySetup = true;
	newLogicHandler.options = &OptionObjects;
	newLogicHandler.worldPrices.clear();
	//If we want to guarantee more jiggies in the logic than is necessary to progress
	newLogicHandler.generousJiggies = CheckOptionActive("GenerousJiggies");
	newLogicHandler.generousNotes = CheckOptionActive("GenerousNotes");
	newLogicHandler.carefulCharting = CheckOptionActive("CarefulCharting");
	newLogicHandler.forceLateImportantItem = CheckOptionActive("LateClockworks");

	std::vector<std::string> lookupIds = { "World1Jiggy","World2Jiggy","World3Jiggy" ,"World4Jiggy" ,"World5Jiggy" ,"World6Jiggy" ,"World7Jiggy","World8Jiggy","World9Jiggy","Hag1Jiggy" };
	for (const std::string& lookup : lookupIds)
	{
		OptionData jiggyOption = GetOption(lookup.c_str());
		if (jiggyOption.active)
			newLogicHandler.worldPrices.push_back(jiggyOption.GetCurrentValueInt());
		else
			newLogicHandler.worldPrices.push_back(jiggyOption.GetDefaultValueInt());
	}

	newLogicHandler.objectsNotRandomized = CheckOptionActive("ObjectsNotRandomized");
	if (newLogicHandler.objectsNotRandomized)
	{
		newLogicHandler.NoRandomizationIDs = GetIdsFromNameSelection(GetVectorFromString(GetOption("ObjectsNotRandomized").currentValue.GetString(), ","));
	}
	else
		newLogicHandler.NoRandomizationIDs.clear();
	newLogicHandler.LevelRestrictedIDs = {Prop_Note,Prop_Treble_Clef};//GetIdsFromNameSelection(GetVectorFromString(GetOption("ObjectsKeptInLevel").currentValue.GetString(), ","));
	newLogicHandler.HintBlacklist = GetIdsFromNameSelection(GetVectorFromString(GetOption("HintBlacklist").currentValue.GetString(), ","));

	LogicHandler::AccessibleThings state;

	LogicHandler::AccessibleThings doneState;

	std::vector<int> OutsideLevel;
	std::vector<int> InsideLevel;
	int currentLogic = LogicSelector.GetCurSel();
	//state.Keys.insert((LogicFilePaths[currentLogic]).StartKey);
	state.KeysInt.insert(std::hash<std::string>{}((LogicFilePaths[currentLogic]).StartKey));

	//Plando Setup
	bool CKPlanned = false;
	//Setup the Plando Warps
	m_progress_description.SetWindowText("Applying Planned");

	for (auto warp : plannedWarps)
	{
		if (warp.first == 0x11 || warp.second == 0x12)
			CKPlanned = true;
		state.SetWarps.push_back(warp);
	}
	//Setup the Plando Items
	for (auto item : plannedItems)
	{
		state.AddSetItem(item.first, item.second);
	}
	
	bool foundUsedNoteLocation = false;

	bool BKMoveRandomize = CheckOptionActive("BKMovesRandomized");
	std::vector<int> BKMOVES{ 0x406,0x407,0x408,0x409,0x410,0x411,0x412 ,0x413 ,0x414 ,0x415,0x416,0x417,0x418,0x419,0x420,0x421,0x422,0x423,0x42A };
	for (int MoveID : BKMOVES)
	{
		int ObjectId = GetObjectFromID(MoveID);
		if (state.UsedItems.count(ObjectId) || state.UsedLocations.count(ObjectId))
		{
			RandomizedObjects[ObjectId].Randomized = true;
			continue;
		}
		RandomizedObjects[ObjectId].Randomized = BKMoveRandomize;
	}

	//Setup any non randomized objects here
	m_progress_description.SetWindowText("Setting up Non-Randomized Items");

	for (int i = 0; i < RandomizedObjects.size(); i++)
	{
		RandomizedObject& item = RandomizedObjects[i];
		bool FoundNoRando = newLogicHandler.NoRandomizationIDs.count(item.PropId) == 1;

		if (item.getItemType() == 6 && state.UsedLocations.count(item.RandoObjectID) != 0 && state.UsedItems.count(item.RandoObjectID) == 0)
		{
			//This is intended to optimize calculations if we don't need to do note checking
			//We don't need to set this to true if we do not leave a note without a set location
			foundUsedNoteLocation;
		}
		if ((!item.Randomized || FoundNoRando == true) && state.UsedItems.count(item.RandoObjectID) == 0 && state.UsedLocations.count(item.RandoObjectID) == 0) //If the object is not randomized Set it to equal itself and continue
		{
			state.AddSetItem(item.RandoObjectID, item.RandoObjectID);
			continue;
		}
	}

	if (newLogicHandler.NoRandomizationIDs.count(Prop_Note) == 0 || foundUsedNoteLocation)
	{
		newLogicHandler.AreNotesRandomized = true;
	}
	else
	{
		newLogicHandler.AreNotesRandomized = false;
	}

	generator = default_random_engine(seed);
	m_progress_description.SetWindowText("Setting up World Order");

	//If we have already planned a warp we cannot turn off randomizing worlds
	if (CheckOptionActive("WorldsRandomized") == false && plannedWarps.empty())
	{
		state.SetWarps.push_back(std::make_pair(0x1, 0x2));
		state.SetWarps.push_back(std::make_pair(0x3, 0x4));
		state.SetWarps.push_back(std::make_pair(0x5, 0x6));
		state.SetWarps.push_back(std::make_pair(0x7, 0x8));
		state.SetWarps.push_back(std::make_pair(0x9, 0xA));
		state.SetWarps.push_back(std::make_pair(0xB, 0xC));
		state.SetWarps.push_back(std::make_pair(0xD, 0xE));
		state.SetWarps.push_back(std::make_pair(0xF, 0x10));
	}
	if (!CKPlanned &&( CheckOptionActive("CKRando") == false || CheckOptionActive("WorldsRandomized") == false)) //If Cauldron Keep should be randomized
	{
		state.SetWarps.push_back(std::make_pair(0x11, 0x12));
	}

	//Add any unused world entrances into the vectors
	for (int i = 0; i < WorldData.size(); i++)
	{
		if (!newLogicHandler.ContainsEntrance(&state, WorldData[i].EntrancePair.first))
		{
			OutsideLevel.push_back(WorldData[i].EntrancePair.first);
		}
		if (!newLogicHandler.ContainsEntrance(&state, WorldData[i].EntrancePair.second))
		{
			InsideLevel.push_back(WorldData[i].EntrancePair.second);
		}
	}

	//Randomize the Worlds Order
	if (CheckOptionActive("WorldsRandomized")||plannedWarps.size()>0)
	{
		std::shuffle(OutsideLevel.begin(), OutsideLevel.end(), generator);
		std::shuffle(InsideLevel.begin(), InsideLevel.end(), generator);

		for (int i = 0; i < OutsideLevel.size(); i++)
		{
			state.SetWarps.push_back(std::make_pair(OutsideLevel[i], InsideLevel[i]));
		}
	}
	
	this->m_progress_description.SetWindowText("Setting up Option Flags");

	for (OptionData data : OptionObjects)
	{
		if (data.active && !data.logicKey.empty())
		{
			//state.Keys.insert(data.logicKey);
			state.KeysInt.insert(std::hash<std::string>{}(data.logicKey));
		}
	}
	for (auto trick : TrickKeys)
	{
		if (trick.active)
		{
			state.KeysInt.insert(std::hash<std::string>{}(trick.key));
		}
	}

	LogicHandler::DebugPrint("Seed: " + std::to_string(seed));

	LogicHandler::DebugPrint("RNG Test: " + std::to_string(generator()));
	m_progressBar.SetPos(65);

	ClearSpoilers();
	m_progress_description.SetWindowText("Creating Spoiler Log");

	AddSpoilerToLog("Start Spoiler Log");
	AddSpoilerToLog("Version: " + Version);
	newLogicHandler.RandoStatusBox = &m_progress_description;
	AddSpoilerToLog("Seed: " + std::to_string(seed));
	AddSpoilerToLog("Logic Used: " + (LogicFilePaths[LogicSelector.GetItemData(LogicSelector.GetCurSel())]).Name + " Hash: " + (LogicFilePaths[LogicSelector.GetItemData(LogicSelector.GetCurSel())]).Hash);
	AddSpoilerToLog("Option File Hash: " + HashFile(GetOptionFilePath()));
	AddSpoilerToLog("Randomizer Addresses Hash: " + HashFile(RandomizerAddressesFile));
	AddSpoilerToLog("Reward Script Edit Hash: " + HashFile(RewardScriptEditAddressesFile));
	AddSpoilerToLog("Entrances Hash: " + HashFile(EntrancesFile));
	AddSpoilerToLog("Logic Files Hash: " + HashFile(LogicFilesFile));
	AddSpoilerToLog("Patch Hash: " + HashFile(PatchFile));

	AddSpoilerToLog("Level Order\n");
	std::vector<int> worldOrder = newLogicHandler.GetWorldsInOrder(&state);

	for (int i = 0; i < worldOrder.size(); i++)
	{
		AddSpoilerToLog("Level: " + std::to_string(worldOrder[i]) + "\n");
	}

	//Update Logic Files

	int itemsToStartWith = -1;
	int holdingGroup = -1;

	for (auto& entry : LogicGroups)
	{
		if (entry.second.SpecialTag == "StartingItemSlots")
		{
			itemsToStartWith = entry.first;
		}
		if (entry.second.SpecialTag == "StartMovesHolder")
		{
			holdingGroup = entry.first;
		}
		newLogicHandler.HandleSpecialTags(entry.second, &state);
	}

	//Move item locations to an inaccessible group unless they are starting items
	if (BKMoveRandomize)
	{
		OptionData startingAmountOption = GetOption("StartingAmount");
		int numberOfStartingItems = startingAmountOption.GetCurrentValueInt();
		if (numberOfStartingItems > LogicGroups[itemsToStartWith].objectIDsInGroup.size())
		{
			numberOfStartingItems = LogicGroups[itemsToStartWith].objectIDsInGroup.size();
			::MessageBox(NULL, "Too many starting items reverting to max amount available", "Error", NULL);
		}
		std::vector<int> items(LogicGroups[itemsToStartWith].objectIDsInGroup);
		LogicGroups[itemsToStartWith].objectIDsInGroup.clear();
		for (; numberOfStartingItems > 0; numberOfStartingItems--)
		{
			if (!items.empty())
			{
				LogicGroups[itemsToStartWith].objectIDsInGroup.push_back(items.back());
				items.pop_back();
			}
		}
		LogicGroups[holdingGroup].objectIDsInGroup = items;
	}


	if (CheckOptionActive("LogicDisabled") == false)
	{
		this->m_progress_description.SetWindowText("Starting Logic Calculation");

		std::vector<int> ObjectsToAssume;
		for (RandomizedObject& object : RandomizedObjects)
		{
			if (state.UsedItems.count(object.RandoObjectID) == 0)
			{
				ObjectsToAssume.push_back(object.RandoObjectID);
			}
		}

		if (CheckOptionActive("UseForwardFill") == false)
		{
			doneState = newLogicHandler.AssumedFill(LogicGroups[startingLogicGroup], ObjectsToAssume, LogicGroups, state, RandomizedObjects, generator);
		}
		else 
		{
			LogicHandler::groupFrequency.clear();
			//Uses the old generation it has all the bias issues for early level placement with moves but it is much faster
			doneState = newLogicHandler.TryRoute(LogicGroups[startingLogicGroup], LogicGroups, {}, {}, state, {}, RandomizedObjects, 0, generator);
		}
		m_progressBar.SetPos(75);
		m_progress_description.SetWindowText("Randomization Complete");
		if (doneState.done == false)
		{
			int iResults = MessageBox(NULL, "Could not find a valid logic path(please try a different seed)\n or continue without logic", MB_OKCANCEL | MB_ICONINFORMATION);
			if (iResults == IDCANCEL)
			{
				failedGeneration = true;
				return;
			}
		}
		failedGeneration = false;
		
	}
	else
	{
		m_progress_description.SetWindowText("Logic Disabled");
		doneState = state;
	}
	char message[256];
	m_progress_description.SetWindowText("Logging active options");

	for (int i = 0; i < OptionObjects.size(); i++)
	{
		if (OptionObjects[i].active)
		{
			if (OptionObjects[i].currentValue.IsEmpty() == true)
			{
				sprintf(message, "Option Active: %s\n", OptionObjects[i].optionName);
			}
			else
			{
				sprintf(message, "Option Active: %s, Current Value %s\n", OptionObjects[i].optionName, OptionObjects[i].currentValue);
			}
			AddSpoilerToLog((std::string)message);
		}
	}
	m_progress_description.SetWindowText("Connecting Warps in Rom");

	RandomizeWarps(doneState);//Edit the done state to include the leftover worlds so we can assign the note prices for the world order
	m_progressBar.SetPos(80);
	m_progress_description.SetWindowText("Editing Files");

	//Map of the Unique Move location identifiers to the level in which they exist
	std::unordered_map<int, int> worldAssociations = { 
		{0x435,0},{0x436,0},{0x438,0},{0x437,0}, //IOH
		{0x426,1},{ 0x425,1 },{0x424,1}, //MT
		{0x427,2},{0x428,2}, //GGM
		{0x431,3},{0x430,3},{0x429,3}, //WW
		{0x434,4},{0x433,4},{0x432,4}, //JRL
		{0x444,5},{0x445,5},{0x446,5}, //TDL
		{0x442,6},{0x443,6},{0x441,6}, //GI
		{0x439,7}, {0x440,7}, //HFP
		{0x447,8}//CCL
	}; //RandoObjectID, Associated Level
	std::unordered_map<int, int> siloLevelIndex = {
		{0x435,0},{0x436,1},{0x438,2},{0x437,3},//IOH
		{0x426,0},{ 0x425,1 },{0x424,2}, //MT
		{0x427,0},{0x428,1}, //GGM
		{0x430,0},{0x431,1},{0x429,2}, //WW
		{0x434,0},{0x433,1},{0x432,2}, //JRL
		{0x444,0},{0x445,1},{0x446,2}, //TDL
		{0x441,0}, {0x442,1},{0x443,2}, //GI
		{0x439,0}, {0x440,1}, //HFP
		{0x447,0}//CCL
	}; //RandoObjectID, Index in Level e.g. Egg aim would be 426,0 because egg aim has the lowest price inside the level

	
	for (int i = 0; i < RandomizedObjects.size(); i++)
	{
		if (RandomizedObjects[i].MoveType == "Silo") 	//Find all silo moveobjects
		{
			int siloIndex = 0;
			for (int j = 0; j < worldOrder.size(); j++)
			{
				if (worldAssociations[RandomizedObjects[i].RandoObjectID] == worldOrder[j]) //Find the associated world in the world order
				{
					int currentWorld = worldOrder[j];

					int inLevelIndex = siloLevelIndex[RandomizedObjects[i].RandoObjectID];

					//Set Note Price
					SetMovePrice(RandomizedObjects[i].RandoObjectID, newLogicHandler.notePrices[siloIndex + inLevelIndex]);
					break;
				}
				//If the silo was not in this world increment the silo counter by the amount of silos were in the current world in the order
				siloIndex += newLogicHandler.siloIndexStep[worldOrder[j]];
				//The first four worlds all have a silo that comes after them in ioh
				if (j  < 4) //Handle changing all of the ioh silo notes
				{

					if (worldAssociations[RandomizedObjects[i].RandoObjectID] == 0 && j == siloLevelIndex[RandomizedObjects[i].RandoObjectID])
					{
						SetMovePrice(RandomizedObjects[i].RandoObjectID, newLogicHandler.notePrices[siloIndex]);
						break;
					}
					siloIndex++;
				}
			}
		}
	}
    RandomizeObjects(doneState);

	m_progress_description.SetWindowText("Setting up Options Changes");


	//TODO:
	//Get Items Placed in specific logic group and then set those flags to true.
	std::vector<int> flagsToSetTrue;
	std::map<int, int> ItemsToGive = { {0x49,0},{0x48,0},{0x4A,0},{0x4E,0},{0x4D,0},{0x40,100},{0x41,100},{0x42,100},{0x43,100},{0x44,100},{0x46,100},{0x47,100} };
	for (auto& entry : LogicGroups)
	{
		if (entry.second.SpecialTag == "StartingItemSlots")
		{
			for (int i = 0; i < FinalRandomizedSet.size(); i++)
			{
				int sourceIndex = GetObjectFromID(FinalRandomizedSet[i].first);
				for (auto& potentialLocation : entry.second.objectIDsInGroup)
				{
					if (FinalRandomizedSet[i].second == potentialLocation)
					{
						flagsToSetTrue.push_back(RewardObjects[RandomizedObjects[sourceIndex].RewardObjectIndex].getCollectedFlag());
						int InventoryId = -1;
						switch (RandomizedObjects[sourceIndex].getItemType())
						{
							case 2: //Honeycomb
								InventoryId = 0x49;
								break;
							case 3: //Glowbo
								InventoryId = 0x48;
								break;
							case 4: //Cheato
								InventoryId = 0x4A;
								break;
							case 7: //Doubloon
								InventoryId = 0x4E;
								break;
							case 8: //Ticket
								InventoryId = 0x4D;
								break;
							default:
								break;
						}
						if(InventoryId != -1)
							ItemsToGive[InventoryId]++;
						break;
					}
				}
			}
			break;
		}
	}

	SetupOptions(flagsToSetTrue,ItemsToGive);

	m_progressBar.SetPos(100);

	m_progress_description.SetWindowText("Building Final Spoiler");

	std::vector<int> MovesInLevel(10, 0);
	for (int i = 0; i < FinalRandomizedSet.size(); i++)
	{
		int sourceIndex = GetObjectFromID(FinalRandomizedSet[i].first);
		int targetIndex = GetObjectFromID(FinalRandomizedSet[i].second);
		if (RandomizedObjects[sourceIndex].Ability != -1 && RandomizedObjects[targetIndex].MapID!=0xA04 && RandomizedObjects[sourceIndex].Randomized)
		{
			AddSpoilerToLog(RandomizedObjects[sourceIndex].MoveName + " In Level " + LogicHandler::WorldPrefixes[RandomizedObjects[targetIndex].LevelIndex]+" at "+ RandomizedObjects[targetIndex].LocationName + "\n");
			MovesInLevel[RandomizedObjects[targetIndex].LevelIndex]++;
		}
		else if(RandomizedObjects[sourceIndex].Ability != -1 && RandomizedObjects[targetIndex].MapID == 0xA04 && RandomizedObjects[sourceIndex].Randomized)
		{
			AddSpoilerToLog(RandomizedObjects[sourceIndex].MoveName + " In Level " + LogicHandler::WorldPrefixes[0] +" at "+ RandomizedObjects[targetIndex].LocationName + "\n");
			MovesInLevel[0]++;
		}
	}
	AddSpoilerToLog("Move Distribution\n");
	AddSpoilerToLog(std::to_string(MovesInLevel[0]) + " Moves In Level " + LogicHandler::WorldPrefixes[0] + "\n");
	for (int i = 0; i < worldOrder.size(); i++)
	{
		AddSpoilerToLog(std::to_string(MovesInLevel[worldOrder[i]]) + " Moves In Level " + LogicHandler::WorldPrefixes[worldOrder[i]] + "\n");
	}
	m_progress_description.SetWindowText("Generating Hints");


	//Generate Hints
	int HintAmount = HintLocations.size();
	std::vector<HintDialog> UnusedHints(HintLocations.begin(),HintLocations.end());

	int hintsUsed = 0;
	bool VerboseNames = CheckOptionActive("VerboseNames");
	std::string hintStyle = GetOption("HintStyle").currentValue.GetString();

	std::vector<std::pair<int, int>> finalHints;

	//Add End Game hints to planned Hints
	plannedHints.push_back(std::make_pair(0x425, 0x9A24));
	plannedHints.push_back(std::make_pair(0x437,0x9A30));
	//Generate Planned Hints
	int plannedRemaining = plannedHints.size();
	for (int i = 0; i < FinalRandomizedSet.size(); i++)
	{
		int plannedHintDialog = -1;
		for (auto& plannedHint : plannedHints)
		{
			if (plannedHint.first == FinalRandomizedSet[i].first)
			{
				plannedHintDialog = plannedHint.second;

				int sourceIndex = GetObjectFromID(FinalRandomizedSet[i].first);
				int targetIndex = GetObjectFromID(FinalRandomizedSet[i].second);
				RandomizedObject& source = RandomizedObjects[sourceIndex];
				RandomizedObject& target = RandomizedObjects[targetIndex];
				for (int hintIndex = 0; hintIndex < UnusedHints.size(); hintIndex++)
				{
					if (UnusedHints[hintIndex].DialogID == plannedHintDialog)
					{
						if (plannedHintDialog != 0x9A24 && plannedHintDialog != 0x9A30)
						{
							finalHints.push_back({ source.RandoObjectID ,plannedHintDialog });
						}
						TooieRandoDlg::ApplyHint(UnusedHints[hintIndex], target, source, true, hintStyle);
						UnusedHints.erase(UnusedHints.begin() + hintIndex);
						hintsUsed++;
						break;
					}
				}
			}
		}
		if (plannedHintDialog == -1 || plannedRemaining == 0)
			continue;
		plannedRemaining--;
	}

	for (int i = 0; i < FinalRandomizedSet.size() && hintsUsed<=HintAmount;i++)
	{
		int sourceIndex = GetObjectFromID(FinalRandomizedSet[i].first);
		int targetIndex = GetObjectFromID(FinalRandomizedSet[i].second);
		RandomizedObject& source = RandomizedObjects[sourceIndex];
		RandomizedObject& target = RandomizedObjects[targetIndex];
		bool FoundNoRando = newLogicHandler.NoRandomizationIDs.count(source.PropId) == 1;
		bool FoundInBlacklist = newLogicHandler.HintBlacklist.count(source.PropId) == 1;
		if (target.MoveType == "Start")
		{
			continue;
		}
		if (source.Randomized && !FoundNoRando && !FoundInBlacklist)
		{
			//Generate a random number and skip choosing this item for hint placement roughly half the time
			std::uniform_int_distribution<> distr(1, 10);
			if (distr(generator)<5)
			{
				continue;
			}
			if (hintsUsed < HintAmount && UnusedHints.size()>0)
			{
				AddSpoilerToLog("Hinted " + (source.MoveName.empty() ? source.ItemTag : source.MoveName)+" at "+ target.LocationName + " on sign " + (*UnusedHints.begin()).Name);
				if ((*UnusedHints.begin()).DialogID != 0x9A24 && (*UnusedHints.begin()).DialogID != 0x9A30)
				{
					finalHints.push_back({ source.RandoObjectID ,(*UnusedHints.begin()).DialogID });
				}
				ApplyHint(*UnusedHints.begin(), target, source, VerboseNames, hintStyle);
				UnusedHints.erase(UnusedHints.begin());
				hintsUsed++;
			}
		}
	}
	//I know I should define these somewhere else but meh
	std::string backup = "I HAVE NO HINT : (";
	std::vector<std::string> funnyHints = 
	{
		"DID YOU KNOW?",
		"A THING IS IN MUMBO'S MOUNTAIN MAYBE",
		"HAVE YOU CHECKED CANARY MARY YET? :>",
		"MAYBE YOU JUST NEED TO BELIEVE",
		"I DUNNO",
		"FISH FISH FISH FISH FISH",
		"YOU DON'T NEED A HINT - ZEN",
		"BREEGULL BLASTER ISN'T REAL : P",
		"L", 
		"CLASSIC HINT ON THE NEXT SIGN",
		"THAT LAST SIGN LIED TO YOU",
		"HAVE YOU EVER HAD A DREAM?",
		"MAN..."
	};
	for (int i = 0; i < UnusedHints.size() ;i++)
	{
		CreateTempFile(DefaultHintTemplate);
		CString editableFile = TooieRandoDlg::GetTempFileString(DefaultHintTemplate);
		std::string hint = backup;
		if(i<funnyHints.size())
		hint = funnyHints[i];

		EditDialogFileByPath(DefaultHintTemplate, 0x9, hint);
		std::string DialogAddress = "0000" + IntToHexString(UnusedHints[i].DialogID);
		transform(DialogAddress.begin(), DialogAddress.end(), DialogAddress.begin(),
			::toupper);
		if (files.find(DialogAddress.c_str()) == files.end())
		{
			return;
		}
		InjectFile(editableFile, files[DialogAddress.c_str()].first);
	}

	if (files.find("gcnewpause") == files.end())
	{
		::MessageBox(NULL, "Failed to find gcnewpause cannot update version number", "Error", NULL);
		return;
	}
	CString gcnewPauseFileLocation = files["gcnewpause"].second;
	CreateTempFile(gcnewPauseFileLocation);
	CString editableFile = TooieRandoDlg::GetTempFileString(gcnewPauseFileLocation);
	//Make sure to update Address if gcnewpause is changed
	ReplaceFileDataAtAddress(0x2880, editableFile, Version.length(), (unsigned char*)Version.c_str());
	InjectFile(editableFile, files["gcnewpause"].first);

	//Add the seed to the crash screen
	if (files.find("gzpublic") == files.end())
	{
		::MessageBox(NULL, "Failed to find gzpublic aborting adding seed to crash screen", "Error", NULL);
		return;
	}
	CString gzPublicFileLocation = files["gzpublic"].second;
	CreateTempFile(gzPublicFileLocation);
	editableFile = TooieRandoDlg::GetTempFileString(gzPublicFileLocation);
	std::string seedString = std::to_string(seed);
	ReplaceFileDataAtAddress(0x2F0, editableFile, seedString.length(), (unsigned char*)seedString.c_str());
	InjectFile(editableFile, files["gzpublic"].first);
	////OutputDebugString("Completed Randomization");
	m_progress_description.SetWindowText("Completed Randomization");

	AddSpoilerToLog("PlannedItemsFormat");

	for (int i = 0; i < finalHints.size(); i++)
	{
		AddSpoilerToLog("HintedItem:" + IntToHexString(finalHints[i].first) + ",HintedDialog:" + IntToHexString(finalHints[i].second) + ",");
	}

	for (int i = 0; i < doneState.SetWarps.size(); i++)
	{
		AddSpoilerToLog("WarpEnt:" + IntToHexString(doneState.SetWarps[i].first) + ",WarpEx:" + IntToHexString(doneState.SetWarps[i].second) + ",");
	}

	for (int i = 0; i < FinalRandomizedSet.size(); i++)
	{
		AddSpoilerToLog("Location:" + IntToHexString(FinalRandomizedSet[i].second) + ",Item:" + IntToHexString(FinalRandomizedSet[i].first) + ",");
	}
}

/// <summary>
/// Creates a hint using the given Location and Source and applies it to the dialog
/// </summary>
void TooieRandoDlg::ApplyHint(HintDialog& hintDialog, RandomizedObject& location, RandomizedObject& source, bool verboseName,std::string style)
{
	CString editableHintLocation;
	CreateTempFile(DefaultHintTemplate);
	CString editableFile = TooieRandoDlg::GetTempFileString(DefaultHintTemplate);
	std::string itemHint = !source.MoveName.empty() && verboseName ? source.MoveName : source.ItemTag;


	std::string locationHint = "";
	if (style == "Verbose")
	{
		locationHint = "at " + location.LocationName;
	}
	else if (style == "Is Reward")
	{
		locationHint = ("in " + LogicHandler::WorldPrefixes[location.LevelIndex] + (!location.isLocationNormal() ? " As A Reward Item" : " As a Normal item"));
	}
	else if (style == "Region")
	{
		std::string foundRegion = "Unknown Region in "+ LogicHandler::WorldPrefixes[location.LevelIndex];
		for (int i = 0; i < Regions.size(); i++)
		{
			if (Regions[i].second.count(location.MapID) != 0)
			{
				foundRegion = Regions[i].first;
			}
		}
		locationHint = "in " + foundRegion;
	}
	std::string hint = itemHint + " found " + locationHint;

	EditDialogFileByPath(DefaultHintTemplate, 0x9, hint);
	std::string DialogAddress = "0000" + IntToHexString(hintDialog.DialogID);
	transform(DialogAddress.begin(), DialogAddress.end(), DialogAddress.begin(),
		::toupper);
	if (files.find(DialogAddress.c_str()) == files.end())
	{
		return;
	}
	InjectFile(editableFile, files[DialogAddress.c_str()].first);

}


/// <summary>
/// Returns the index of an item that can be used as a reward object in the provided vector
/// </summary>
int TooieRandoDlg::FindUnusedRewardObject(std::vector<int> objects)
{
	std::uniform_int_distribution<int>  distr(0, RewardObjects.size() - 1);
	int generatedIdx = distr(generator);
	for (int find = 0; find < RewardObjects.size(); find++)
	{
		int replacementIndex = (generatedIdx + find) % RewardObjects.size();
		auto newSourceit = std::find(objects.begin(), objects.end(), RewardObjects[replacementIndex].associatedRandoObjectID);
		if (newSourceit != objects.end())
		{
			return replacementIndex;
		}
	}
	return -1;
}
/// <summary>
/// Get the level index of the given MapID
/// </summary>
int TooieRandoDlg::GetLevelIndexFromMapId(int MapID)
{

	for (int levelIndex = 0; levelIndex < mapIDGroups.size(); levelIndex++)
	{
		if (std::find(mapIDGroups[levelIndex].begin(), mapIDGroups[levelIndex].end(), MapID) != mapIDGroups[levelIndex].end())//Check through each level and see if the map is within one of these
		{
			return levelIndex;
		}
	}
	char message[256];
	sprintf(message, "Could not find Level for Map %s\n", MapID);
	////OutputDebugString(_T(message));
	return -1;
}

/// <summary>
/// Find a location in the given level that has not been used yet and return its rando object id
/// </summary>
int TooieRandoDlg::FindFreeLocationInLevel(std::vector<int> locations, int levelIndex)
{
	char message[256];
	sprintf(message, "Map Found In Level %d with %d items\n", levelIndex, levelObjects[levelIndex].size());
	////OutputDebugString(_T(message));

	std::vector<int> freeLocationsInLevel;
	for (int i = 0; i < levelObjects[levelIndex].size(); i++)
	{
		auto replacementit = std::find(locations.begin(), locations.end(), levelObjects[levelIndex][i]);
		if (replacementit != locations.end())
		{
			freeLocationsInLevel.push_back(levelObjects[levelIndex][i]);
		}
	}
	std::shuffle(freeLocationsInLevel.begin(), freeLocationsInLevel.end(), generator);
	if(freeLocationsInLevel.size()>0)
	return freeLocationsInLevel[0];

	::MessageBox(NULL, "Logic Error Could Not Find Free Location (please try another seed)", "Error", NULL);
	////OutputDebugString("Location Could Not Be Found \n");
 	return -1;
}

std::vector<int> TooieRandoDlg::FindFreeLocationsInLevel(std::vector<int> locations, int levelIndex)
{
	std::vector<int> freeLocationsInLevel;
	for (int i = 0; i < levelObjects[levelIndex].size(); i++)
	{
		auto replacementit = std::find(locations.begin(), locations.end(), levelObjects[levelIndex][i]);
		if (replacementit != locations.end())
		{
			freeLocationsInLevel.push_back(levelObjects[levelIndex][i]);
		}
	}
	std::shuffle(freeLocationsInLevel.begin(), freeLocationsInLevel.end(), generator);
	return freeLocationsInLevel;
}

void TooieRandoDlg::SaveSeedToFile()
{
	std::fstream myfile;
	myfile.open(UsedSeedsFile, std::ios::app);
	time_t timestamp;
	char message[256];
	sprintf(message, "Seed %i\n", seed);
	////OutputDebugString(_T(message));
	time(&timestamp);
	std::string str = std::to_string(seed)+" "+ std::ctime(&timestamp);
	myfile << str;
}
void TooieRandoDlg::ClearSpoilers()
{
	remove((SpoilerLogFile+std::to_string(seed) + ".txt").c_str());
}
void TooieRandoDlg::AddSpoilerToLog(std::string spoiler)
{
	std::fstream myfile;
	myfile.open(SpoilerLogFile+std::to_string(seed) + ".txt", std::ios::app);
	time_t timestamp;
	char message[256];
	time(&timestamp);
	std::string str = spoiler + " \n";
	myfile << str;
}


std::string TooieRandoDlg::GetOptionFilePath()
{
	std::string fileToLoad;
	if (FileExists(CustomRandomizerOptionsFile))
	{
		fileToLoad = CustomRandomizerOptionsFile;
	}
	else
	{
		fileToLoad = RandomizerOptionsFile;
	}
	return fileToLoad;
}

/// <summary>
/// Load the options from the options file
/// </summary>
void TooieRandoDlg::LoadOptions(CString filePath)
{
	OptionObjects.clear();
	option_list.DeleteAllItems();
	std::ifstream myfile(filePath);
	std::string line;
	try {
		if (!myfile.is_open()) {
			throw std::runtime_error("Error: Could not open the file Randomizer Option File.");
		}
	}
	catch (const std::exception& ex) {
		::MessageBox(NULL, ex.what(), "Error", NULL);
		return;
	}
	char message[1024];
	myfile.clear();
	myfile.seekg(0);
	if (myfile.peek() == std::ifstream::traits_type::eof()) {
		::MessageBox(NULL, "Error: The file is empty.", "Error", NULL);
		return;
	}

	myfile.clear();
	myfile.seekg(0);
	while (std::getline(myfile, line)) // Read each line from the file
	{
		if (line[0] == '/')
			continue;
		AddOption(OptionData::Deserialize(line));
	}
	myfile.close();
}

/// <summary>
/// Load the edits to be done to scripts from the file
/// </summary>
void TooieRandoDlg::LoadScriptEdits()
{
    ScriptEdits.clear();
    std::ifstream myfile(RewardScriptEditAddressesFile);
    std::string line;
    try {
        if (!myfile.is_open()) {
            throw std::runtime_error("Error: Could not open the file for reward script edit addresses.");
        }
    }
    catch (const std::exception& ex) {
        ::MessageBox(NULL, ex.what(), "Error", NULL);
        return;
    }
    char message[256];
    myfile.clear();
    myfile.seekg(0);

    if (myfile.peek() == std::ifstream::traits_type::eof()) {
        ::MessageBox(NULL, "Error: The file is empty.", "Error", NULL);
        return;
    }

    myfile.clear();
    myfile.seekg(0);
    while (std::getline(myfile, line)) // Read each line from the file
    {
		std::string ScriptIdStr = GetStringAfterTag(line, "AssociatedScript:", ",");
		std::string ScriptEditOffset = GetStringAfterTag(line, "ScriptOffset:", ",");
		std::string EditType = GetStringAfterTag(line, "EditType:", ",");
		std::string RewardIndex = GetStringAfterTag(line, "RewardIndex:", ",");

        if (line[0] == '/')
            continue;

		char* endPtr;
        int index = GetScriptIndex(ScriptIdStr.c_str()); //Get the asset index for the script address
        if (index == -1)
            return;
        int offset = strtol(ScriptEditOffset.c_str(), &endPtr, 16);
        int editType = strtol(EditType.c_str(), &endPtr, 16);
        int rewardIndex = strtol(RewardIndex.c_str(), &endPtr, 16);

        ScriptEdit scriptEdit = ScriptEdit(index, editType, offset, rewardIndex);
        ScriptEdits.push_back(scriptEdit);

    }
    myfile.close();
}

/// <summary>
/// Load the entrances from the file
/// </summary>
void TooieRandoDlg::LoadEntrances(bool useGameData)
{
	Entrances.clear();
	std::ifstream myfile(EntrancesFile);
	std::string line;
	try {
		if (!myfile.is_open()) {
			throw std::runtime_error("Error: Could not open the file for Entrances.");
		}
	}
	catch (const std::exception& ex) {
		::MessageBox(NULL, ex.what(), "Error", NULL);
		return;
	}
	char message[256];
	myfile.clear();
	myfile.seekg(0);

	if (myfile.peek() == std::ifstream::traits_type::eof()) {
		::MessageBox(NULL, "Error: The file is empty.", "Error", NULL);
		return;
	}

	myfile.clear();
	myfile.seekg(0);
	while (std::getline(myfile, line)) // Read each line from the file
	{
		if (line[0] == '/')
			continue;

		std::string EntranceName = GetStringAfterTag(line, "EntranceName:", ",");
		std::string loadingZoneStr = GetStringAfterTag(line, "LoadingZone:", ",");
		std::string warpStr = GetStringAfterTag(line, "WarpID:", ",");
		std::string mapIDStr = GetStringAfterTag(line, "MapID:", ",");
		std::string scriptStr = GetStringAfterTag(line, "AssociatedScript:", ",");
		std::string EntranceIDStr = GetStringAfterTag(line, "EntranceID:", ",");
		std::string ShuffleGroupStr = GetStringAfterTag(line, "ShuffleGroup:", ",");
		std::string ExitIdStr = GetStringAfterTag(line, "ExitId:", ",");

		std::vector<int> fileOffsetsVector;
		fileOffsetsVector = GetIntVectorFromString(GetStringAfterTag(line, "FileOffsets:[", "],").c_str(), ",");
		std::vector<int> entranceOffsetsVector;
		entranceOffsetsVector = GetIntVectorFromString(GetStringAfterTag(line, "EntranceOffsets:[", "],").c_str(), ",");

		char* endPtr;
		if (useGameData && files.find(mapIDStr.c_str()) == files.end() && GetScriptIndex(scriptStr.c_str()) == -1)
		{
			return;
		}
		int scriptIndex = GetScriptIndex(scriptStr.c_str()); //Get the asset index for the script address
		if (useGameData && scriptIndex == -1 && files[mapIDStr.c_str()].first == -1)
			return;

		int entranceId = strtol(EntranceIDStr.c_str(), &endPtr, 16);

		int warpId = strtol(warpStr.c_str(), &endPtr, 16);
		int loadingZone = strtol(loadingZoneStr.c_str(), &endPtr, 16);

		int exitId = strtol(ExitIdStr.c_str(), &endPtr, 16);
		int shuffleGroup = ShuffleGroupStr.size()>0 ? strtol(ShuffleGroupStr.c_str(), &endPtr, 16) : -1;

		Entrance entrance = Entrance();
		entrance.EntranceName = EntranceName;
		entrance.EntranceID = entranceId;
		entrance.fileOffsets = fileOffsetsVector;
		entrance.entranceOffsets = entranceOffsetsVector;
		entrance.MapID = mapIDStr.c_str();
		entrance.shuffleGroup = shuffleGroup;
		if(useGameData)
		entrance.EntranceIndex = files.find(mapIDStr.c_str()) != files.end() ? files[mapIDStr.c_str()].first : scriptIndex; //If there is a map index use it otherwise use the script index
		entrance.ExitId = exitId;
		entrance.LoadingZoneId = loadingZone;
		entrance.WarpId = warpId;
		Entrances.push_back(entrance);

	}
	myfile.close();
}


/// <summary>
/// Load the Plandos from the files
/// </summary>
void TooieRandoDlg::LoadPlando(std::string path)
{

	plannedWarps.clear();
	plannedItems.clear();
	plannedHints.clear();

	std::ifstream plandoSettingsFile(path.c_str());
	std::string line;
	try {
		if (!plandoSettingsFile.is_open()) {
			throw std::runtime_error("Error: Could not open the file for Planned Settings.");
		}
	}
	catch (const std::exception& ex) {
		::MessageBox(NULL, ex.what(), "Error", NULL);
		return;
	}

	plandoSettingsFile.clear();
	plandoSettingsFile.seekg(0);
	while (std::getline(plandoSettingsFile, line)) // Read each line from the file
	{
		if (line[0] == '/')
			continue;
		std::string EntranceStr = GetStringAfterTag(line, "WarpEnt:", ",");
		std::string ExitStr = GetStringAfterTag(line, "WarpEx:", ",");
		if (!EntranceStr.empty())
		{
			int entrance = strtol(EntranceStr.c_str(), NULL, 16);
			int exit = strtol(ExitStr.c_str(), NULL, 16);
			plannedWarps.push_back(std::make_pair(entrance, exit));
			continue;
		}
		std::string LocationStr = GetStringAfterTag(line, "Location:", ",");
		std::string ItemStr = GetStringAfterTag(line, "Item:", ",");
		if (!LocationStr.empty())
		{
			int location = strtol(LocationStr.c_str(), NULL, 16);
			int itemSource = strtol(ItemStr.c_str(), NULL, 16);
			plannedItems.push_back(std::make_pair(location, itemSource));
			continue;
		}
		std::string HintItemStr = GetStringAfterTag(line, "HintedItem:", ",");
		std::string HintDialogStr = GetStringAfterTag(line, "HintedDialog:", ",");
		if (!HintItemStr.empty())
		{
			int hintItem = strtol(HintItemStr.c_str(), NULL, 16);
			int hintDialog = strtol(HintDialogStr.c_str(), NULL, 16);
			plannedHints.push_back(std::make_pair(hintItem, hintDialog));
		}
	}
	plandoSettingsFile.close();

}


/// <summary>
/// Load the Trick Keys from the file
/// </summary>
void TooieRandoDlg::LoadTrickKeys(std::string path)
{

	TrickKeys.clear();

	std::ifstream tricksFile(path.c_str());
	std::string line;
	try {
		if (!tricksFile.is_open()) {
			throw std::runtime_error("Error: Could not open the file for Planned Settings.");
		}
	}
	catch (const std::exception& ex) {
		::MessageBox(NULL, ex.what(), "Error", NULL);
		return;
	}

	tricksFile.clear();
	tricksFile.seekg(0);
	while (std::getline(tricksFile, line)) // Read each line from the file
	{
		if (line[0] == '/')
			continue;
		std::string keyStr = GetStringAfterTag(line, "Key:", ",");
		std::string activeStr = GetStringAfterTag(line, "Active:", ",");
		std::string trickNameStr = GetStringAfterTag(line, "TrickName:", ",");
		TrickKeys.push_back({activeStr == "true", keyStr,trickNameStr });
	}
	tricksFile.close();

}

/// <summary>
/// Make both warps connected so they maintain continuity when walking through them in either direction
/// </summary>
/// <param name="entrance"></param>
/// <param name="exit"></param>
void TooieRandoDlg::ConnectWarp(int entrance, int exit)
{
	int entranceIndex = GetEntranceByID(entrance);
	int exitIndex = GetEntranceByID(exit);
	if (entranceIndex == -1 || exitIndex == -1)
	{
		return;
	}
	CString entranceFileLocation = m_list.GetItemText(Entrances[entranceIndex].EntranceIndex, 4);
	CString exitFileLocation = m_list.GetItemText(Entrances[exitIndex].EntranceIndex, 4);
	//This is for if we are editing the maps or a script because it's offset by a0 in maps
	int entranceMapAdjustment = 0;
	if (!Entrances[entranceIndex].MapID.IsEmpty())
	{
		entranceMapAdjustment = 0xA0;
	}
	int exitMapAdjustment = 0;
	if (!Entrances[exitIndex].MapID.IsEmpty())
	{
		exitMapAdjustment = 0xA0;
	}
	for (int i = 0; i < Entrances[exitIndex].fileOffsets.size();i++)
	{
		std::vector<unsigned char> warp1Buffer(2, 0);
		WriteIntToBuffer(warp1Buffer.data(), 0, Entrances[entranceIndex].WarpId - exitMapAdjustment, 2);
		ReplaceFileDataAtAddress(Entrances[exitIndex].fileOffsets[i], exitFileLocation, 0x2, &(warp1Buffer[0]));

		std::vector<unsigned char> entrance1Buffer(1, 0);
		WriteIntToBuffer(entrance1Buffer.data(), 0, Entrances[entranceIndex].LoadingZoneId, 1);
		ReplaceFileDataAtAddress(Entrances[exitIndex].entranceOffsets[i], exitFileLocation, 0x1, &(entrance1Buffer[0]));
	}
	
	for (int i = 0; i < Entrances[entranceIndex].fileOffsets.size(); i++)
	{
		std::vector<unsigned char> warp2Buffer(2, 0);
		WriteIntToBuffer(warp2Buffer.data(), 0, Entrances[exitIndex].WarpId - entranceMapAdjustment, 2);
		ReplaceFileDataAtAddress(Entrances[entranceIndex].fileOffsets[i], entranceFileLocation, 0x2, &(warp2Buffer[0]));

		std::vector<unsigned char> entrance2Buffer(1, 0);
		WriteIntToBuffer(entrance2Buffer.data(), 0, Entrances[exitIndex].LoadingZoneId, 1);
		ReplaceFileDataAtAddress(Entrances[entranceIndex].entranceOffsets[i], entranceFileLocation, 0x1, &(entrance2Buffer[0]));
	}
	char message[256];
	sprintf(message, "Warp %s Connected to %s\n", Entrances[entranceIndex].EntranceName.c_str(), Entrances[exitIndex].EntranceName.c_str());
	AddSpoilerToLog((std::string)(message));
	////OutputDebugString(_T(message));
	InjectFile(entranceFileLocation, Entrances[entranceIndex].EntranceIndex);
	InjectFile(exitFileLocation, Entrances[exitIndex].EntranceIndex);

}

/// <summary>
/// Return the ID
/// </summary>
int TooieRandoDlg::GetEntranceByID(int entranceID)
{
	auto findEntrance = [entranceID](Entrance& object) {return object.EntranceID == entranceID; };
	auto it = std::find_if(Entrances.begin(), Entrances.end(), findEntrance);
	if (it != Entrances.end())
		return it - Entrances.begin();
	else
		return -1;
}

/// <summary>
/// Get a vector of entranceIDs that are in the shuffle group
/// </summary>
/// <param name="shuffleGroup"></param>
/// <returns></returns>
std::vector<int> TooieRandoDlg::GetAllEntrancesInShuffleGroup(int shuffleGroup)
{
	std::vector<int> returnVector;
	for (int i = 0; i < Entrances.size(); i++)
	{
		if (Entrances[i].shuffleGroup == shuffleGroup)
			returnVector.push_back(Entrances[i].EntranceID);
	}
	return returnVector;
}

void TooieRandoDlg::RandomizeWarps(LogicHandler::AccessibleThings& state)
{
	//Shuffle groups containing the all of the groups that have a shufle group id
	std::unordered_map<int,std::vector<int>> shuffleGroups;
	//Contains the exitIDs associated from the groups with the given shuffle group id
	std::unordered_map<int, std::vector<int>> pairShuffleGroups;
	std::vector<int> shuffleGroupsPresent;
	for (int i = 0; i < Entrances.size(); i++)
	{
		if (Entrances[i].shuffleGroup > 0)
		{
			if (std::find(shuffleGroupsPresent.begin(), shuffleGroupsPresent.end(), Entrances[i].shuffleGroup) == shuffleGroupsPresent.end()) {
				shuffleGroupsPresent.push_back(Entrances[i].shuffleGroup);
			}
			shuffleGroups[Entrances[i].shuffleGroup].push_back(Entrances[i].EntranceID);
			pairShuffleGroups[Entrances[i].shuffleGroup].push_back(Entrances[i].ExitId);
		}
	}
	for (int i = 0; i < state.SetWarps.size(); i++)
	{
		int entrance = std::get<0>(state.SetWarps[i]);
		int exit = std::get<1>(state.SetWarps[i]);
		int shuffleGroup = Entrances[GetEntranceByID(exit)].shuffleGroup;

		shuffleGroups[shuffleGroup].erase(std::remove(shuffleGroups[shuffleGroup].begin(), shuffleGroups[shuffleGroup].end(),exit), shuffleGroups[shuffleGroup].end());
		pairShuffleGroups[shuffleGroup].erase(std::remove(pairShuffleGroups[shuffleGroup].begin(), pairShuffleGroups[shuffleGroup].end(), entrance), pairShuffleGroups[shuffleGroup].end());

		ConnectWarp(entrance, exit);
	}
	AddSpoilerToLog("End Logic Warps\n");
	AddSpoilerToLog("Randomize Leftover Warps\n");

	for (int i = 0;i< shuffleGroupsPresent.size();i++)
	{
		std::vector<int> entrances;
		std::vector<int> exits;
		entrances = shuffleGroups[shuffleGroupsPresent[i]];
		exits = pairShuffleGroups[shuffleGroupsPresent[i]];
		std::shuffle(entrances.begin(), entrances.end(), generator);
		std::shuffle(exits.begin(), exits.end(), generator);
		for (int i = 0; i < entrances.size();i++)
		{
			state.SetWarps.push_back(std::make_pair(exits[i], entrances[i]));
			ConnectWarp(exits[i], entrances[i]);
		}
	}
}
void TooieRandoDlg::SetMovePrice(int source, int price)
{
	LogicHandler::DebugPrintPriority(LogicHandler::objectsList[source].LocationName+" "+IntToHexString(source) + " to price " + std::to_string(price),3);
	CString newFileLocation = m_list.GetItemText(RewardObjects[LogicHandler::objectsList[source].RewardObjectIndex].associatedScripts[0], 4);
	std::vector<unsigned char> buffer(2, 0);
	WriteIntToBuffer(buffer.data(), 0, price, 2);
	ReplaceFileDataAtAddress(LogicHandler::objectsList[source].ScriptOffset+0xC, newFileLocation, 2, &buffer[0]);
	InjectFile(newFileLocation, RewardObjects[LogicHandler::objectsList[source].RewardObjectIndex].associatedScripts[0]);
}
void TooieRandoDlg::SetupMoveData(int source, int target)
{
		int sourceIndex = GetObjectFromID(source);
		int targetIndex = GetObjectFromID(target);

		//<AbilityId,DialogIndex>
		std::map<int, int> MOVENAMES = 
		{
			{0x14,0xE}, //Grip Grab
			{0x15,0xF}, //Breegull Blaster
			{0x16,0x10}, //Egg Aim
			{0x19,0xC}, //Bill Drill
			{0x1A,0xD}, //Beak Bayonet
			{0x1B,0x5}, //Airborne Egg Aim
 			{0x1C,0x6}, //Split-Up
			{0x1D,0x13}, //Wing Whack
			{0x1E,0x11}, //Talon Torpedo
			{0x1F,0x12}, //Sub Aqua
			{0x20,0x1B}, //T-Rex Roar
			{0x21,0x14}, //Shack Pack
			{0x22,0x15}, //Glide
			{0x23,0x17}, //Snooze Pack
			{0x24,0x18}, //Leg Spring
			{0x25,0x16}, //Claw Clamber Boots
			{0x26,0x8}, //Springy Step
			{0x27,0x9}, //Taxi Pack
			{0x28,0xA}, //Hatch
			{0x29,0x7}, //Pack Whack
			{0x2A,0x19}, //Sack Pack
			{0x2B,0x1A}, //Amaze O Gaze
			{0x2C,0x1}, //Fire Eggs
			{0x2D,0x2}, //Grenade Eggs
			{0x30,0x1C}, //Fast Swim
			{0x2E,0x3},//Clockwork Eggs
			{0x2F,0x4}, //Ice Eggs
			{0x32,0x1D}, //Breegull Bash
			//BK Moves
			{0x0,0x1E},//Barge
			{0x1,0x1F},//Bomb
			{0x2,0x20},//Bust
			{0x4,0x21},//Peck
			{0x5,0x22},//Climb
			{0x6,0x23},//Egg Shoot
			{0x7,0x24},//FeatheryFlap
			{0x8,0x25},//FlapFLip
			{0x9,0x26},//Flight
			{0xA,0x27},//High Jump
			{0xB,0x28},//Rat a tat rap
			{0xC,0x29},//Roll
			{0xD,0x2A},//Shock Spring
			{0xE,0x2B},//Wading Boots
			{0xF,0x2C},//Dive
			{0x10,0x2D},//TalonTrot
			{0x11,0x2E},//TurboTrainer
			{0x12,0x2F},//Wonderwing
			{0x31,0x41}//Blue Eggs
		};

		int D_GlOWBOREWARDNAMES[] =
		{
			0x2F, //MT MUMBO
			0x30, //MT Humba
			0x31, //GGM MUMBO
			0x32, //GGM Humba
			0x33, //WW MUMBO
			0x34, //WW Humba
			0x35, //JRL MUMBO
			0x36, //JRL Humba
			0x37, //TDL MUMBO
			0x38, //TDL Humba
			0x39, //GI MUMBO
			0x3A, //GI Humba
			0x3B, //HFP MUMBO
			0x3C, //HFP Humba
			0x3D, //CCL MUMBO
			0x3E, //CCL Humba
			0x3F, //IOH MUMBO
			0x40  //IOH Humba

		};

		if (RewardObjects[RandomizedObjects[targetIndex].RewardObjectIndex].associatedScripts.size()==0)
			return;

		CString newFileLocation = m_list.GetItemText(RewardObjects[RandomizedObjects[targetIndex].RewardObjectIndex].associatedScripts[0], 4);

        std::vector<unsigned char> buffer;
		
		if (RandomizedObjects[targetIndex].MoveType == "Silo")
		{
			if (RandomizedObjects[sourceIndex].Ability != -1)
			{
				buffer.push_back(RandomizedObjects[sourceIndex].Ability);
				ReplaceFileDataAtAddress(RandomizedObjects[targetIndex].ScriptOffset + 0xA, newFileLocation, 0x1, &(buffer[0]));
				buffer.clear();
				buffer.push_back(MOVENAMES[RandomizedObjects[sourceIndex].Ability]);
				ReplaceFileDataAtAddress(RandomizedObjects[targetIndex].ScriptOffset + 0xE, newFileLocation, 0x1, &(buffer[0]));
			}
			else
			{
				buffer.push_back(0x55);
				ReplaceFileDataAtAddress(RandomizedObjects[targetIndex].ScriptOffset + 0xA, newFileLocation, 0x1, &(buffer[0]));
				buffer.clear();
				buffer.push_back(RewardObjects[RandomizedObjects[sourceIndex].RewardObjectIndex].itemType << 0x8);
				buffer.push_back(RewardObjects[RandomizedObjects[sourceIndex].RewardObjectIndex].itemType & 0xFF);
				buffer.push_back(RewardObjects[RandomizedObjects[sourceIndex].RewardObjectIndex].itemId << 0x8);
				buffer.push_back(RewardObjects[RandomizedObjects[sourceIndex].RewardObjectIndex].itemId & 0xFF);
				ReplaceFileDataAtAddress(RandomizedObjects[targetIndex].ScriptOffset, newFileLocation, 0x4, &(buffer[0]));
				
				
				if (RandomizedObjects[sourceIndex].PropId == Prop_Glowbo)
				{
					buffer.clear();
					//For some reason they decrement the title index in sumole so you have to increment it to compensate
					buffer.push_back(D_GlOWBOREWARDNAMES[RandomizedObjects[sourceIndex].Data.FlagOrRotation - 1]+1);
					ReplaceFileDataAtAddress(RandomizedObjects[targetIndex].ScriptOffset + 0xE, newFileLocation, 0x1, &(buffer[0]));
				}
				else //Remove the Title for Silos with items
				{
					buffer.clear();
					buffer.push_back(0);
					ReplaceFileDataAtAddress(RandomizedObjects[targetIndex].ScriptOffset + 0xE, newFileLocation, 0x1, &(buffer[0]));
				}
			}
			InjectFile(newFileLocation, RewardObjects[RandomizedObjects[targetIndex].RewardObjectIndex].associatedScripts[0]);
		}
		else if (RandomizedObjects[targetIndex].MoveType == "Individual")
		{
			if (RandomizedObjects[targetIndex].DialogData.length() > 0)
			{
				std::string dialogData = RandomizedObjects[targetIndex].DialogData;
				std::string AssociatedDialog = GetStringAfterTag(dialogData, "AssociatedDialog:", ","); //The address of the dialog to reference
				std::string DialogStartOffset = GetStringAfterTag(dialogData, "DialogStartOffset:", ","); //The offset to the changes within the dialog file
				std::string DialogLength = GetStringAfterTag(dialogData, "DialogLength:", ","); //The length of the data to replace
				std::string DialogLineLengthOffset = GetStringAfterTag(dialogData, "DialogLineLengthOffset:", ","); //The offset in the dialog file to the length control for the changed line
				if (files.find(AssociatedDialog.c_str()) == files.end())
				{
					return;
				}

				std::string NameToShow;
				if (RandomizedObjects[sourceIndex].MoveName.length() > 0)
				{
					NameToShow = RandomizedObjects[sourceIndex].MoveName;
				}
				else
				{
					NameToShow = RandomizedObjects[sourceIndex].ItemTag;
				}
				transform(NameToShow.begin(), NameToShow.end(), NameToShow.begin(),
					::toupper);
				CString dialogFileLocation = files[AssociatedDialog.c_str()].second;
				char* endPtr;
				int dialogOffset = strtol(DialogStartOffset.c_str(), &endPtr, 16);
				int dialogLength = strtol(DialogLength.c_str(), &endPtr, 16);
				int dialogLineLengthOffset = strtol(DialogLineLengthOffset.c_str(), &endPtr, 16);
				unsigned char buffer[1];
				GetFileDataAtAddress(dialogLineLengthOffset, dialogFileLocation, 0x1, buffer);
				int result = int(buffer[0]);
				//Remove the length of the original move from the dialog length
				result -= dialogLength;
				//Add the length of the the inserted text
				result += NameToShow.length();
				buffer[0] = result;
				CreateTempFile(dialogFileLocation);
				CString editableFile = GetTempFileString(dialogFileLocation);
				ReplaceFileDataAtAddress(dialogLineLengthOffset, editableFile, 1, buffer);
				
				ReplaceFileDataAtAddressResize(dialogOffset, editableFile, dialogLength, NameToShow.length(), (unsigned char*)NameToShow.c_str());
				InjectFile(editableFile, GetAssetIndex(AssociatedDialog.c_str()));
			}
			int sourceRewardIndex = RandomizedObjects[sourceIndex].RewardObjectIndex;
			SetRewardScript(RandomizedObjects[targetIndex].RewardObjectIndex, GetCollectibleFromCollectibleId(RandomizedObjects[sourceIndex].collectableId), RewardObjects[sourceRewardIndex].itemId);
		}
}

void TooieRandoDlg::CreateTempFile(CString filePath)
{
	std::ifstream inputFile(filePath.GetString(), std::ios::binary);

	std::string FilePath = filePath.GetString();
	if (!inputFile.is_open()) {
		std::cerr << "Error opening file for readinf: " << filePath << std::endl;
		return;
	}

	// Create a temporary file to write the modified data
	std::string tempFilePath = FilePath + "_modified.bin";
	std::ofstream tempFile(tempFilePath, std::ios::binary);
	if (!tempFile.is_open()) {
		std::cerr << "Error opening temporary file for writing: " << tempFilePath << std::endl;
		inputFile.close();
		return;
	}
	tempFile << inputFile.rdbuf();
}
CString TooieRandoDlg::GetTempFileString(CString filePath)
{
	return filePath + "_modified.bin";
}

int TooieRandoDlg::FindRewardFlagOffset(int itemType, int itemFlag)
{
    int offset = 0;
    switch (itemType)
    {

    case 0: //Jinjo
        offset = itemFlag * 3;
            offset += 0x2EDF;
        break;

    case 1: //Jiggy
        offset = itemFlag *2;
        offset += 0x2F67;
        break;

    case 2: //Honeycomb
        offset = itemFlag *2;
        offset += 0x301B;
        break;

    case 3: //Glowbo
        offset = itemFlag *2;
        offset += 0x304F;
        break;

    case 7: //Doubloon
        offset = itemFlag + 0x31DB;
        break;

    case 8: //Ticket
        offset = itemFlag +0x31FB;
        break;

    case 4: //Cheato
        offset = itemFlag << 1;
        offset += 0x3073;
        break;
	case 9: //Move Item
		//This is handled in the CHJIGSAWDANCE
		offset = itemFlag + 0x814;
		break;
    default:
        break;
    }
    return offset;

}

int TooieRandoDlg::GetReward(int itemType, int itemFlag)
{
	if (itemType >= 0x9)
	{
		return 0;
	}
	char hexString[9];
	snprintf(hexString, sizeof(hexString), "%08X", core4Start);
	if (files.find(hexString) == files.end())
	{
		return 0;
	}

    CString newFileLocation = files[hexString].second;
    unsigned char* buffer;
    buffer = new unsigned char[1];
	int offset = FindRewardFlagOffset(itemType, itemFlag);
    GetFileDataAtAddress(offset, newFileLocation, 0x1, buffer);
	int result = int(buffer[0]);
	delete[] buffer;
	return result;
}

/// <summary>
/// Sets the spawn flag for reward items
/// </summary>
/// <param name="itemType"></param>
/// <param name="itemFlag"></param>
/// <param name="value">The index of the flag from the start of the spawned item section of flags</param>
void TooieRandoDlg::SetReward(int itemType, int itemFlag, int value)
{
	std::vector<unsigned char> buffer;
	CString editableFile;
	switch (itemType)
	{
		case 9:
			buffer.push_back((unsigned char)value);
			editableFile = TooieRandoDlg::GetTempFileString(files["chjigsawdance"].second);
			ReplaceFileDataAtAddress(FindRewardFlagOffset(itemType, itemFlag), editableFile, 0x1, &buffer[0]);
			InjectFile(editableFile, files["chjigsawdance"].first);
			break;
		default:
			char hexString[9];
			snprintf(hexString, sizeof(hexString), "%08X", core4Start);
			if (files.find(hexString) == files.end())
			{
				return;
			}
			CString newFileLocation = files[hexString].second;
			buffer.push_back((unsigned char)value);

			ReplaceFileDataAtAddress(FindRewardFlagOffset(itemType, itemFlag), newFileLocation, 0x1, &buffer[0]);
			InjectFile(newFileLocation, files[hexString].first);
			break;
	}
	
}

void TooieRandoDlg::SetRewardScript(int reward,Collectable item, int itemFlag)
{
    for (int j = 0;j < RewardObjects[reward].associatedScripts.size();j++)
    {
        CString newFileLocation = m_list.GetItemText(RewardObjects[reward].associatedScripts[j], 4);
        for (int i = 0; i < ScriptEdits.size();i++)
        {
            if (ScriptEdits[i].scriptIndex == RewardObjects[reward].associatedScripts[j] && RewardObjects[reward].itemIndex == ScriptEdits[i].rewardIndex)
            {
                std::vector<unsigned char> buffer;
                if (ScriptEdits[i].editType == ScriptEdit_Item_Type)
                {
                    buffer.push_back(item.ItemType);
                    ReplaceFileDataAtAddress(ScriptEdits[i].associatedOffset, newFileLocation, 0x1, &buffer[0]);
                }
                else if (ScriptEdits[i].editType == ScriptEdit_Item_Flag)
                {
                    buffer.push_back((unsigned char)itemFlag);
                    ReplaceFileDataAtAddress(ScriptEdits[i].associatedOffset, newFileLocation, 0x1, &buffer[0]);
                }
                else if (ScriptEdits[i].editType == ScriptEdit_Item_SpawnPropId)
                {
                    buffer.push_back((unsigned char)((item.SpawnerPropId >> 8) & 0xFF)); // Push the high byte (0x01)
                    buffer.push_back((unsigned char)(item.SpawnerPropId & 0xFF));
                    ReplaceFileDataAtAddress(ScriptEdits[i].associatedOffset, newFileLocation, 0x2, &buffer[0]);
                }
				else if (ScriptEdits[i].editType ==ScriptEdit_Item_RealPropId)
				{
					buffer.push_back((unsigned char)((item.RealPropId >> 8) & 0xFF)); // Push the high byte (0x01)
					buffer.push_back((unsigned char)(item.RealPropId & 0xFF));
					ReplaceFileDataAtAddress(ScriptEdits[i].associatedOffset, newFileLocation, 0x2, &buffer[0]);
				}
            }
        }
        InjectFile(newFileLocation, RewardObjects[reward].associatedScripts[j]);
    }
}

void TooieRandoDlg::ClearReward(int itemType, int itemFlag)
{
    SetReward(itemType, itemFlag, 0);
}
void TooieRandoDlg::ClearRewards()
{
    for (int i = 0;i < RewardObjects.size();i++)
    {
        ClearReward(RewardObjects[i].itemType, RewardObjects[i].itemId);
    }
}

bool TooieRandoDlg::CanBeReward(int itemType)
{
    switch (itemType)
    {
    case Prop_Jinjo: //Jinjo
        break;
    case Prop_Jiggy: //Jiggy
        break;
    case Prop_Honeycomb: //Honeycomb
        break;
    case Prop_Glowbo: //Glowbo
        break;
    case Prop_Ticket: //Ticket
        break;
    case Prop_Doubloon: //Doubloon
        break;
    case Prop_CheatoPage: //Cheato
        break;
	case Prop_CUSTOM_MOVE_ITEM: //Custom Move Item
		break;
    default:
        return false;
        break;
    }
    return true;
}

void TooieRandoDlg::OnEnChangeSeedEntry()
{
	CString inputText;
    SeedEntry.GetWindowText(inputText);
    std::hash<std::string> hash_fn;
	char* p;
	long converted = strtol(inputText.GetString(), &p, 10);
	//Check if the string is numerical or if it exceeds 10 million this is used so that you can use all generated hash seeds without needing the original input
	if (*p || abs(converted)<10000000) {
		size_t hash_value = hash_fn(inputText.GetString());
		seed = static_cast<int>(hash_value);
	}
	else {
		seed = strtol(inputText.GetString(), &p, 10);
	}
	char message[256];
	sprintf(message, "Seed: %d\n", seed);
	////OutputDebugString(_T(message));
}

void TooieRandoDlg::OnDblclkListdecompressedfiles(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
	CString newFileLocation = m_list.GetItemText(pNMItemActivate->iItem, 4);
	ShellExecute(NULL, "open", newFileLocation, NULL, NULL, SW_SHOWNORMAL);
	*pResult = 0;
}

void TooieRandoDlg::OnRclickListdecompressedfiles(NMHDR* pNMHDR, LRESULT* pResult)
{

	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
	if (pNMItemActivate->iItem != -1)
	{
		//*pResult = 0;
		this->SetForegroundWindow();    // Bring the first dialog to the front
		char* endPtr;
		CChangeLength cChangeLengthDialog(this, pNMItemActivate->iItem);
		cChangeLengthDialog.DoModal();
	}
}

UINT RandomizationThread(LPVOID pParam) {
	TooieRandoDlg* dlg = (TooieRandoDlg*)(pParam);

	while (!dlg->stopNow) 
	{
		
			dlg->LoadElements(); //Load Objects/Moves/Edits
		
		dlg->m_progressBar.SetPos(50);
		dlg->m_progress_description.SetWindowText("Starting Randomization");
		dlg->m_progress_description.SetWindowText("Loading Planned Items");
		dlg->LoadPlando();
		dlg->RandomizeElements(); //Randomize
		dlg->m_progressBar.SetPos(100);
		if (failedGeneration == false)
		{
			AfxMessageBox(_T("Randomization Complete!"));
			dlg->m_reRandomizeButton.ShowWindow(SW_SHOW);
			dlg->OnBnClickedButtonsaverom();
		}
		else
		{
			dlg->m_progress_description.SetWindowText("Generation Failed");
		}
		dlg->stopNow = true;
	}

	// Signal main thread to close/destroy progress bar
	//::PostMessage(dlg->randobar->GetSafeHwnd(), WM_CLOSE, 0, 0);
	return TRUE;
}

void TooieRandoDlg::OnBnClickedDecompressgame2()
{
	Randomize = true;
	KillDecompressGameThread();
	// TODO: Add your control notification handler code here
	CString editedRom = "output\\edited_rom.rom";
	CString fileOpen;
	CFileDialog m_ldFile(TRUE, NULL, "Game.rom", OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, "ROM (*.v64;*.z64;*.rom;*.bin;*.zlb)|*.v64;*.z64;*.rom;*.bin;*.zlb|", this);
	int didRead = m_ldFile.DoModal();
	if ((didRead == IDCANCEL) || (m_ldFile.GetPathName() == ""))
		return;

	if (didRead == FALSE)
		return;
	char buffer[MAX_PATH];        // Buffer for the directory path

	GetCurrentDirectory(MAX_PATH, buffer);
	CString currentDirectory = buffer;

	fileCount = 0;
	CString command;
	command.Format(("/c xdelta\\xdelta.exe -f -d -s \"%s\" \""+ (std::string)PatchFile+"\" \"%s\"").c_str(), m_ldFile.GetPathName(), editedRom);

	// Set up the startup info structure
	STARTUPINFO si;
	ZeroMemory(&si, sizeof(STARTUPINFO));
	si.cb = sizeof(STARTUPINFO);

	// Set up the process information structure
	PROCESS_INFORMATION pi;
	ZeroMemory(&pi, sizeof(PROCESS_INFORMATION));

	// Create a full command line (including cmd.exe for the `/c` flag)
	CString fullCommand;
	fullCommand.Format("cmd.exe %s", command);

	// Start the process
	if (CreateProcess(
		NULL,                            // Application name (NULL means use command line)
		fullCommand.GetBuffer(),         // Command line
		NULL,                            // Process security attributes
		NULL,                            // Thread security attributes
		FALSE,                           // Handle inheritance
		0,                               // Creation flags
		NULL,                            // Environment block (use parent process's environment)
		currentDirectory,                // Current directory
		&si,                             // Startup information
		&pi                              // Process information
	))
	{
		// Wait for the process to complete
		WaitForSingleObject(pi.hProcess, INFINITE);

		// Close process and thread handles
		CloseHandle(pi.hProcess);
		CloseHandle(pi.hThread);

		////OutputDebugString(_T("Process completed successfully.\n"));
	}
	else
	{
		// Handle error
		DWORD error = GetLastError();
		CString errorMessage;
		errorMessage.Format(_T("Failed to create process. Error code: %lu\n"), error);
		////OutputDebugString(errorMessage);
	}

	m_list.DeleteAllItems();
	for (int i = 5; i >= 0; i--)
		m_list.DeleteColumn(i);
	m_list.InsertColumn(0, "Address", LVCFMT_LEFT, 200);
	m_list.InsertColumn(1, "Uncompressed Size", LVCFMT_LEFT, 100);
	m_list.InsertColumn(2, "Compressed Size", LVCFMT_LEFT, 100);
	m_list.InsertColumn(3, "Type", LVCFMT_LEFT, 60);
	m_list.InsertColumn(4, "Path", LVCFMT_LEFT, 300);
	m_list.InsertColumn(5, "Internal Name", LVCFMT_LEFT, 100);


	m_list.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);

	CString gameNameStr = "Banjo-Tooie";

	CString filePathString = buffer;
	filePathString.Append("\\"+editedRom);

	this->strROMPath = filePathString;
	this->gameNameStr = gameNameStr;

	int size = GetSizeFile(this->strROMPath);
	m_progressBar.SetRange(0, 100);
	m_progressBar.SetPos(0);
	m_progressBar.ShowWindow(SW_SHOW);
	m_progress_description.ShowWindow(SW_SHOW);
	m_progress_description.SetWindowText("Decompressing Rom");

	killThread = false;
	lastSearchSpot = -1;
	decompressGamethread = AfxBeginThread(&TooieRandoDlg::DecompressGameThread, this);

	// Get the thread handle (use CWinThread's m_hThread)
	HANDLE hThread = decompressGamethread->m_hThread;

	int zlibGame = GetZLibGameName(gameNameStr);
	m_injectButton.ShowWindow(SW_SHOW);
	m_saveROMButton.ShowWindow(SW_SHOW);

	
}

LRESULT TooieRandoDlg::OnThreadComplete(WPARAM wParam, LPARAM lParam)
{
	AfxBeginThread(RandomizationThread, this);


	return 0;
}


void TooieRandoDlg::OnDblclkOptionList(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
	if (OptionObjects[option_list.GetItemData(pNMItemActivate->iItem)].alwaysTrue)
	{
		return;
	}

	if (option_list.GetItemText(pNMItemActivate->iItem, 0) == "Y")
	{
		option_list.SetItemText(pNMItemActivate->iItem, 0, "N");
	}
	else
	{
		option_list.SetItemText(pNMItemActivate->iItem, 0, "Y");

	}
	OptionObjects[option_list.GetItemData(pNMItemActivate->iItem)].active = !OptionObjects[option_list.GetItemData(pNMItemActivate->iItem)].active;
	SaveOptions(CustomRandomizerOptionsFile);
	*pResult = 0;
}

void TooieRandoDlg::OnEnChangeVariableEdit()
{
	if (selectedOption != -1)
	{
		VariableEdit.GetWindowTextA(OptionObjects[selectedOption].currentValue);
		option_list.SetItemText(selectedOption, 2, OptionObjects[selectedOption].currentValue);
		SaveOptions(CustomRandomizerOptionsFile);
	} 
}


void TooieRandoDlg::OnBnClickedSelectAdd()
{
	int optionIndex = option_list.GetItemData(selectedOption);
	if (SelectionList.GetCurSel() == -1)
		return;

	if (OptionObjects[optionIndex].OptionType == "multiselect")
	{
		if (OptionObjects[optionIndex].currentValue != "")
			OptionObjects[optionIndex].currentValue.Append(",");
		OptionObjects[optionIndex].currentValue.Append(OptionObjects[optionIndex].possibleSelections[SelectionList.GetCurSel()].c_str());

	}
	if (OptionObjects[optionIndex].OptionType == "singleSelect")
	{
		OptionObjects[optionIndex].currentValue=OptionObjects[optionIndex].possibleSelections[SelectionList.GetCurSel()].c_str();
	}
	option_list.SetItemText(selectedOption, 2, OptionObjects[optionIndex].currentValue);
	RedrawSelectionList(optionIndex);
	SaveOptions(CustomRandomizerOptionsFile);
}


void TooieRandoDlg::OnBnClickedSelectRemove()
{
	int optionIndex = option_list.GetItemData(selectedOption);
	if (SelectionList.GetCurSel() == -1)
		return;

	CString valueToRemove= "";
	CString copyCurrent = OptionObjects[optionIndex].currentValue;
	copyCurrent.Insert(0,",");
	copyCurrent.Append(",");
	valueToRemove.Format(",%s,", OptionObjects[optionIndex].possibleSelections[SelectionList.GetCurSel()].c_str());
	if (OptionObjects[optionIndex].currentValue == valueToRemove)
		OptionObjects[optionIndex].currentValue = "";
	int foundIndex = copyCurrent.Find(valueToRemove);
	if (foundIndex == 0)
	{
		OptionObjects[optionIndex].currentValue.Delete(foundIndex, valueToRemove.GetLength() - 1);
	}
	else if (foundIndex != -1)
	{
		OptionObjects[optionIndex].currentValue.Delete(foundIndex-1, valueToRemove.GetLength() - 1);
	}
	option_list.SetItemText(selectedOption, 2, OptionObjects[optionIndex].currentValue);
	SelectionList.InsertString(SelectionList.GetCurSel(), OptionObjects[optionIndex].possibleSelections[SelectionList.GetCurSel()].c_str());
	SelectionList.DeleteString(SelectionList.GetCurSel());
	SaveOptions(CustomRandomizerOptionsFile);
}

void TooieRandoDlg::OnBnClickedLogicEditorButton()
{
	LogicCreator logicCreator = new LogicCreator(this);
	logicCreator.DoModal();
}

/// <summary>
/// Load the file names and paths for the option selections
/// </summary>
void TooieRandoDlg::LoadLogicFileOptions()
{
	LogicFilePaths = LogicGroup::LoadLogicFileOptions();
	UpdateLogicSelector();
}

void TooieRandoDlg::UpdateLogicSelector()
{
	LogicSelector.ResetContent();
	for (int i = 0; i < LogicFilePaths.size(); i++)
	{
		LogicSelector.AddString((LogicFilePaths[i]).Name.c_str());
		LogicSelector.SetItemData(i, i);
	}
	if (LogicFilePaths.size() > 0)
		LogicSelector.SetCurSel(0);
	LogicGroup::LoadLogicGroupsFromFile(LogicGroups, (LogicFilePaths[LogicSelector.GetItemData(0)]).Path.c_str());
}

//Unused Remove
void TooieRandoDlg::OnBnClickedLogicCheck()
{
	if (m_list.GetItemCount() == 0)
	{
		MessageBox("Please Load a Tooie Rom Before making a logic check");
		return;
	}
	LoadObjects(false);
	//LoadMoves(false);
	LogicGroup::LoadLogicGroupsFromFile(LogicGroups, (LogicFilePaths[LogicSelector.GetItemData(LogicSelector.GetCurSel())]).Path.c_str());

	int startingLogicGroup = (LogicFilePaths[LogicSelector.GetCurSel()]).StartGroup;


	/// <summary>
	/// All of the LogicGroups that have already been recognized as accessible
	/// </summary>
	std::set<int> lookedAtLogicGroups;

	/// <summary>
	/// All of the dependents of added logic groups that did not fulfill the requirements
	/// </summary>
	std::set<int> nextLogicGroups;

	std::set<int> viableLogicGroups;

	LogicHandler newLogicHandler;
	std::unordered_map<int, RandomizedObject> objectMap;
	for (const auto& obj : RandomizedObjects) {
		newLogicHandler.objectsList[obj.RandoObjectID] = obj;
		if (obj.isLocationNormal() && obj.Randomized)
			newLogicHandler.normalLevelObjectsMapAll[obj.LevelIndex].insert(obj.RandoObjectID);
	}

	for (const auto& obj : Entrances) {
		newLogicHandler.EntranceList[obj.EntranceID] = obj;
	}
	newLogicHandler.options = &OptionObjects;
	std::vector<std::string> lookupIds = {"World1Jiggy","World2Jiggy","World3Jiggy" ,"World4Jiggy" ,"World5Jiggy" ,"World6Jiggy" ,"World7Jiggy","World8Jiggy","World9Jiggy","Hag1Jiggy" };
	newLogicHandler.worldPrices.clear();
	for (const std::string& lookup : lookupIds)
	{
		OptionData jiggyOption = GetOption(lookup.c_str());
		if(jiggyOption.active)
		newLogicHandler.worldPrices.push_back(jiggyOption.GetCurrentValueInt());
		else
		newLogicHandler.worldPrices.push_back(jiggyOption.GetDefaultValueInt());
	}
	newLogicHandler.objectsNotRandomized = CheckOptionActive("ObjectsNotRandomized");
	if (newLogicHandler.objectsNotRandomized)
	{
		newLogicHandler.NoRandomizationIDs = GetIdsFromNameSelection(GetVectorFromString(GetOption("ObjectsNotRandomized").currentValue.GetString(), ","));
	}
	else
		newLogicHandler.NoRandomizationIDs.clear();
	newLogicHandler.LevelRestrictedIDs = {};// GetIdsFromNameSelection(GetVectorFromString(GetOption("ObjectsKeptInLevel").currentValue.GetString(), ","));

	LogicHandler::AccessibleThings state;
	generator = default_random_engine(seed);

	LogicHandler::AccessibleThings doneState;
	LogicHandler::groupFrequency.clear();
	doneState = newLogicHandler.TryRoute(LogicGroups[startingLogicGroup],LogicGroups,lookedAtLogicGroups, nextLogicGroups,state, viableLogicGroups,RandomizedObjects,0, generator);
	
	if(doneState.done)
		MessageBox("Logic Check Successful");
}

void TooieRandoDlg::OnClickedDevmode()
{

	if (m_devMode.GetCheck() == BST_CHECKED)
	{
		m_loadEditedRomButton.ShowWindow(SW_SHOW);
		m_logicEditorButton.ShowWindow(SW_SHOW);
		m_internal_search.ShowWindow(SW_SHOW);
		m_debugMode.ShowWindow(SW_SHOW);
		m_debugLevel.ShowWindow(SW_SHOW);
		m_performanceCheckButton.ShowWindow(SW_SHOW);
		//m_logicCheckButton.ShowWindow(SW_SHOW);
	}
	else
	{
		m_loadEditedRomButton.ShowWindow(SW_HIDE);
		m_logicEditorButton.ShowWindow(SW_HIDE);
		m_logicCheckButton.ShowWindow(SW_HIDE);
		m_internal_search.ShowWindow(SW_HIDE);
		m_debugMode.ShowWindow(SW_HIDE);
		m_debugLevel.ShowWindow(SW_HIDE);
		m_performanceCheckButton.ShowWindow(SW_HIDE);
	}
}

void TooieRandoDlg::OnBnClickedLogicTrackerButton()
{
	LogicTracker logicTracker = new LogicTracker(this);
	logicTracker.DoModal();
}

void TooieRandoDlg::SaveOptions(CString settingsFile)
{
	FILE* outFile = fopen(settingsFile, "wb");
	if (outFile == NULL)
	{
		MessageBox("Cannot open output file");
		return;
	}

	for (auto const& option : OptionObjects)
	{
		std::string optionString = OptionData::Serialize(option);
		fprintf(outFile,optionString.c_str());
		fprintf(outFile,"\n");
	}
	fclose(outFile);
}

void TooieRandoDlg::OnBnClickedExportSettingsButton()
{
	CString fileOpen;

	CFileDialog m_svFile(FALSE, NULL, (RandomizerOptionsFile), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, "OUT Settings (*.txt)|*.txt|", this);

	int isFileOpened2 = m_svFile.DoModal();
	if (isFileOpened2 == IDCANCEL|| m_svFile.GetFileName() == "")
		return;
	fileOpen = m_svFile.GetPathName();
	SaveOptions(fileOpen);
}

void TooieRandoDlg::OnBnClickedImportSettingsButton()
{
	CString fileOpen;

	CFileDialog m_ldFile(TRUE, NULL, RandomizerOptionsFile, NULL, "IN Settings (*.txt) |*.txt| ", this);
	int didRead = m_ldFile.DoModal();
	if ((didRead == IDCANCEL) || (m_ldFile.GetPathName() == ""))
		return;
	if (didRead == FALSE)
		return;
	fileOpen = m_ldFile.GetPathName();
	LoadOptions(fileOpen);
	SaveOptions(CustomRandomizerOptionsFile);
}

void TooieRandoDlg::OnItemclickOptionList(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
	

	int OptionIndex = option_list.GetItemData(pNMItemActivate->iItem);
	selectedOption = pNMItemActivate->iItem;
	if (OptionIndex == -1)
		return;
	if (OptionObjects[OptionIndex].OptionType == "value")
	{
		VariableEdit.SetWindowText(OptionObjects[OptionIndex].currentValue);
		VariableEdit.ShowWindow(SW_SHOW);
		SelectionList.ShowWindow(SW_HIDE);
		SelectionListAdd.ShowWindow(SW_HIDE);
		SelectionListRemove.ShowWindow(SW_HIDE);
		VariableEdit.SetReadOnly(FALSE);
		VariableEdit.ModifyStyle(0, ES_NUMBER);
	}
	else if (OptionObjects[OptionIndex].OptionType == "multiselect")
	{

		SelectionList.ResetContent();
		for (int i = 0; i < OptionObjects[OptionIndex].possibleSelections.size(); i++)
		{
			CString valueToFind = "";
			CString copyCurrent = OptionObjects[OptionIndex].currentValue;
			copyCurrent.Insert(0, ",");
			copyCurrent.Append(",");
			valueToFind.Format(",%s,", OptionObjects[OptionIndex].possibleSelections[i].c_str());
			int foundIndex = copyCurrent.Find(valueToFind);
			//If we have the element in the current value insert an X: to the start
			SelectionList.AddString((
				(foundIndex == -1?"":"X: ") +
				OptionObjects[OptionIndex].possibleSelections[i]).c_str());
		}
		VariableEdit.ShowWindow(SW_HIDE);
		SelectionList.ShowWindow(SW_SHOW);
		SelectionListAdd.ShowWindow(SW_SHOW);
		SelectionListRemove.ShowWindow(SW_SHOW);
		SelectionList.SetWindowText(OptionObjects[OptionIndex].currentValue);
	}
	else if (OptionObjects[OptionIndex].OptionType == "singleSelect")
	{

		RedrawSelectionList(OptionIndex);
		VariableEdit.ShowWindow(SW_HIDE);
		SelectionList.ShowWindow(SW_SHOW);
		SelectionListAdd.ShowWindow(SW_SHOW);
		SelectionListRemove.ShowWindow(SW_HIDE);
		SelectionList.SetWindowText(OptionObjects[OptionIndex].currentValue);
	}
	else 
	{
		VariableEdit.ShowWindow(SW_SHOW);
		VariableEdit.SetReadOnly(TRUE);
		SelectionList.ShowWindow(SW_HIDE);
		SelectionListAdd.ShowWindow(SW_HIDE);
		SelectionListRemove.ShowWindow(SW_HIDE);
	}
	*pResult = 1;
		
}

/// <summary>
/// Edits the temporary dialog file for the given table address and injects it
/// </summary>
/// <param name="dialog"></param>
/// <param name="lineLengthOffset"></param>
/// <param name="dialogToSet"></param>
/// <returns></returns>
bool TooieRandoDlg::EditDialogFileByAddress(std::string dialog,int lineLengthOffset, std::string dialogToSet)
{
	if (files.find(dialog.c_str()) == files.end())
	{
		return false;
	}

	CString dialogFileLocation = files[dialog.c_str()].second;
	
	if (!EditDialogFileByPath(dialogFileLocation,lineLengthOffset,dialogToSet))
		return false;
	CString editableFile = GetTempFileString(dialogFileLocation);
	InjectFile(editableFile, GetAssetIndex(dialog.c_str()));
	return true;
}

/// <summary>
/// Edits the temporary dialog file but does not inject it
/// </summary>
/// <param name="filepath"></param>
/// <param name="lineLengthOffset"></param>
/// <param name="dialogToSet"></param>
/// <returns></returns>
bool TooieRandoDlg::EditDialogFileByPath(CString filepath, int lineLengthOffset, std::string dialogToSet)
{
	CreateTempFile(filepath);
	CString editableFile = GetTempFileString(filepath);
	transform(dialogToSet.begin(), dialogToSet.end(), dialogToSet.begin(),
		::toupper);
	std::ifstream input(editableFile, std::ios::binary);

	std::vector<char> bytes(
		(std::istreambuf_iterator<char>(input)),
		(std::istreambuf_iterator<char>()));

	input.close();
	int originalTextSize = bytes[lineLengthOffset];
	std::vector<unsigned char> buffer;
	buffer.push_back(dialogToSet.size());
	ReplaceFileDataAtAddress(lineLengthOffset, editableFile, 1, &(buffer[0]));
	buffer.clear();
	ReplaceFileDataAtAddressResize(lineLengthOffset + 1, editableFile, originalTextSize, dialogToSet.length(), (unsigned char*)dialogToSet.c_str());
	return true;
}

void TooieRandoDlg::RedrawSelectionList(int OptionIndex)
{
	SelectionList.SetRedraw(false);
	SelectionList.ResetContent();
	for (int i = 0; i < OptionObjects[OptionIndex].possibleSelections.size(); i++)
	{
		CString valueToFind = "";
		CString copyCurrent = OptionObjects[OptionIndex].currentValue;
		copyCurrent.Insert(0, ",");
		copyCurrent.Append(",");
		valueToFind.Format(",%s,", OptionObjects[OptionIndex].possibleSelections[i].c_str());
		int foundIndex = copyCurrent.Find(valueToFind);
		//If we have the element in the current value insert an X: to the start
		SelectionList.AddString((
			(foundIndex == -1 ? "" : "X: ") +
			OptionObjects[OptionIndex].possibleSelections[i]).c_str());
	}
	SelectionList.SetRedraw(true);
}

void TooieRandoDlg::OnIdok()
{
}


void TooieRandoDlg::OnBnClickedPlandoButton()
{

	
	PlannedItemsMenu PlandoMenu = new PlannedItemsMenu(this);
	PlandoMenu.DoModal();
	
}

void TooieRandoDlg::OnEnChangeSearchInternal()
{
	CString searchText;
	m_internal_search.GetWindowText(searchText);
	int foundItem = FindItemInListCtrl(m_list, searchText, 5);
	if (foundItem!=-1)
	{
		m_list.EnsureVisible(foundItem, true);
	}
}

void TooieRandoDlg::OnBnClickedDebugToggle()
{
	LogicHandler::debug = m_debugMode.GetCheck() == BST_CHECKED;
}

void TooieRandoDlg::OnEnChangeDebugLevel()
{
	CString number;
	m_debugLevel.GetWindowText(number);
	LogicHandler::debugLevel = atoi(number);
}

void TooieRandoDlg::OnBnClickedPerformanceCheck()
{
	{
		std::vector<std::string> RequiredKeys = {"1","5","50000"};
		std::unordered_set<std::string> Keys;
		bool foundKeys = false;
		for (int i = 0; i < 5000000; i++)
		{
			Keys.insert(std::to_string(i));
		}
		m_progressBar.SetPos(10);

		for (const auto& key : RequiredKeys)
		{
			foundKeys = true;
			if (Keys.count(key) == 0)
			{
				foundKeys = false;
				break;
			}
		}

		m_progressBar.SetPos(20);
	}
	{
		std::vector<int> RequiredKeys = {1,5,50000};
		std::unordered_set<int> Keys;
		for (int i = 0; i < 5000000; i++)
		{
			Keys.insert(i);
		}
		bool foundKeys = false;
		m_progressBar.SetPos(30);

		for (const auto& key : RequiredKeys)
		{
			foundKeys = true;
			if (Keys.count(key) == 0)
			{
				foundKeys = false;
				break;
			}
		}
		m_progressBar.SetPos(50);
	}
	{
		std::vector<int> RequiredKeys = { 1,5,50000 };
		std::unordered_set<int> Keys(5000000);
		for (int i = 0; i < 5000000; i++)
		{
			Keys.insert(i);
		}
		bool foundKeys = false;
		m_progressBar.SetPos(30);

		for (const auto& key : RequiredKeys)
		{
			foundKeys = true;
			if (Keys.count(key) == 0)
			{
				foundKeys = false;
				break;
			}
		}
		m_progressBar.SetPos(50);
	}
	// TODO: Add your control notification handler code here
}

void TooieRandoDlg::OnBnClickedValidTricks()
{
	TrickSelector trickSelector = new TrickSelector(this);
	LoadTrickKeys();
	trickSelector.DoModal();
}
