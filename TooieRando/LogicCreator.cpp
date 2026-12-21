#include "stdafx.h"
#include "LogicCreator.h"
#include "TooieRando.h"
#include "TooieRandoDlg.h"
#include "LogicGroup.h"
#include "RandomizedObject.h"
#include "HelperFunctions.h"
#include <sstream>
#include <iostream>
#include <iomanip>
#include <fstream>
#include <istream>
#include <map>
#include "Moves.h"
#include "DataPaths.h"

std::map<int,LogicGroup> LogicGroups;
std::vector<RandomizedObject*> UngroupedObjects;

std::vector <int> LogicGroupIndices;//The indices of the associated logic group in the logic group vector as they show up in the control list
std::vector <int> DependentGroupIndices;//The indices of the associated logic group in the logic group vector as they show up in the dependent list

std::vector <RandomizedObject*> groupedObjects;

std::vector <int> MoveIDs; //Vector of all of the moveIDs that are currently shown

CString lastSavePath = "";
int selectedGroup = -1;

std::vector <int> previousGroups;

int selectedRequirementSet = -1;
LogicCreator::LogicCreator(CWnd* pParent) : CDialog(LogicCreator::IDD)
{

}

LogicCreator::~LogicCreator()
{
}

void LogicCreator::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LOGIC_GROUP_LIST, logicGroupsList);
	DDX_Control(pDX, IDC_OBJECT_IN_GROUP_LIST, objectsInGroupList);
	DDX_Control(pDX, IDC_UNGROUPED_LIST, ungroupedObjectsList);
	DDX_Control(pDX, IDC_DEPENDENT_GROUP_LIST, dependentGroupsList);
	DDX_Control(pDX, IDC_REQUIRED_MOVE_LIST, requiredMovesList);
	DDX_Control(pDX, IDC_REQUIRED_ITEM_LIST, requiredItemsList);

	DDX_Control(pDX, IDC_DEPENDENT_GROUP_SELECT, dependentGroupSelector);
	DDX_Control(pDX, IDC_REQUIRED_MOVE_SELECTION, requiredMoveSelector);
	DDX_Control(pDX, IDC_REQUIRED_ITEM_SELECTION, requiredItemSelector);

	DDX_Control(pDX, IDC_ADD_DEPENDENT, addDependentGroupButton);
	DDX_Control(pDX, IDC_REMOVE_DEPENDENT, removeDependentGroupButton);
	DDX_Control(pDX, IDC_ADD_REQUIRED_MOVE, addRequiredMoveButton);
	DDX_Control(pDX, IDC_REMOVE_REQUIRED_MOVE, removeRequiredMoveButton);
	DDX_Control(pDX, IDC_ADD_REQUIRED_ITEM, addRequiredItemButton);
	DDX_Control(pDX, IDC_REMOVE_REQUIRED_ITEM, removeRequiredItemButton);

	DDX_Control(pDX, IDC_GROUP_NAME_EDIT_BOX, groupNameBox);
	DDX_Control(pDX, IDC_CREATE_NEW_GROUP, newGroupButton);
	DDX_Control(pDX, IDC_DELETE_GROUP, removeGroupButton);
	DDX_Control(pDX, IDC_REQUIRED_ITEM_NUMBER, numRequiredItemsBox);

	DDX_Control(pDX, IDC_REQUIREMENT_SELECTOR, requirementSetSelector);
	DDX_Control(pDX, IDC_REQUIREMENT_SET_EDITBOX, requirementSetNameBox);
	DDX_Control(pDX, IDC_CREATE_NEW_REQUIREMENT_SET, addRequirementSetButton);
	DDX_Control(pDX, IDC_DELETE_REQUIREMENTSET, deleteRequirementSetButton);

	DDX_Control(pDX, IDC_REWARD_KEY, keyRewardBox);
	DDX_Control(pDX, IDC_REQUIRED_KEY_LIST, requiredKeysList);
	DDX_Control(pDX, IDC_REQUIRED_KEY_SELECTION, requiredKeySelector);
	DDX_Control(pDX, IDC_ADD_REQUIRED_KEY, addRequiredKeyButton);
	DDX_Control(pDX, IDC_REMOVE_REQUIRED_KEY, removeRequiredKeyButton);

	DDX_Control(pDX, IDC_SEARCH_GROUPS_BOX, groupSearchBox);
	DDX_Control(pDX, IDC_SEARCH_GROUPED_BOX, groupedSearchBox);
	DDX_Control(pDX, IDC_SEARCH_UNGROUPED_BOX, ungroupedSearchBox);

	DDX_Control(pDX, IDC_DEPENDENT_SHUFFLEGROUP, shuffleGroupBox);
	DDX_Control(pDX, IDC_ASSOCIATEDWARP, associatedWarpBox);
	DDX_Control(pDX, IDC_SPECIAL_TAG, specialTagBox);

	DDX_Control(pDX, IDC_INCIDENTAL_CHECK, IncidentalCheckBox);
}
BEGIN_MESSAGE_MAP(LogicCreator, CDialog)
	ON_LBN_SELCHANGE(IDC_LOGIC_GROUP_LIST, &LogicCreator::OnLbnSelchangeLogicGroupList)
	ON_BN_CLICKED(IDC_ADD_REQUIRED_MOVE, &LogicCreator::OnBnClickedAddRequiredMove)
	ON_BN_CLICKED(IDC_REMOVE_REQUIRED_MOVE, &LogicCreator::OnBnClickedRemoveRequiredMove)
	ON_BN_CLICKED(IDC_ADD_REQUIRED_ITEM, &LogicCreator::OnBnClickedAddRequiredItem)
	ON_BN_CLICKED(IDC_REMOVE_REQUIRED_ITEM, &LogicCreator::OnBnClickedRemoveRequiredItem)
	ON_BN_CLICKED(IDC_REMOVE_DEPENDENT, &LogicCreator::OnBnClickedRemoveDependent)
	ON_BN_CLICKED(IDC_ADD_DEPENDENT, &LogicCreator::OnBnClickedAddDependent)
	ON_LBN_SELCHANGE(IDC_OBJECT_IN_GROUP_LIST, &LogicCreator::OnLbnSelchangeObjectInGroupList)
	ON_LBN_SELCHANGE(IDC_UNGROUPED_LIST, &LogicCreator::OnLbnSelchangeUngroupedList)
	ON_BN_CLICKED(IDC_CREATE_NEW_GROUP, &LogicCreator::OnBnClickedCreateNewGroup)
	ON_BN_CLICKED(IDC_DELETE_GROUP, &LogicCreator::OnBnClickedDeleteGroup)
	ON_NOTIFY(NM_DBLCLK, IDC_LOGIC_GROUP_LIST, &LogicCreator::OnDblclkLogicGroupList)
	ON_EN_CHANGE(IDC_GROUP_NAME_EDIT_BOX, &LogicCreator::OnEnChangeGroupNameEditBox)
	ON_NOTIFY(NM_DBLCLK, IDC_UNGROUPED_LIST, &LogicCreator::OnDblclkUngroupedList)
	ON_NOTIFY(NM_DBLCLK, IDC_OBJECT_IN_GROUP_LIST, &LogicCreator::OnDblclkObjectInGroupList)
	ON_BN_CLICKED(IDC_LOADLOGICFILEBUTTON, &LogicCreator::OnBnClickedLoadlogicfilebutton)
	ON_BN_CLICKED(IDC_SAVELOGICFILEBUTTON, &LogicCreator::OnBnClickedSavelogicfilebutton)
	ON_NOTIFY(NM_DBLCLK, IDC_DEPENDENT_GROUP_LIST, &LogicCreator::OnDblclkDependentGroupList)
	ON_BN_CLICKED(IDC_CREATE_NEW_REQUIREMENT_SET, &LogicCreator::OnBnClickedCreateNewRequirementSet)
	ON_BN_CLICKED(IDC_DELETE_REQUIREMENTSET, &LogicCreator::OnBnClickedDeleteRequirementset)
	ON_CBN_SELCHANGE(IDC_REQUIREMENT_SELECTOR, &LogicCreator::OnCbnSelchangeRequirementSelector)
	ON_CBN_DBLCLK(IDC_REQUIREMENT_SELECTOR, &LogicCreator::OnDblclkRequirementSelector)
	ON_EN_CHANGE(IDC_REQUIREMENT_SET_EDITBOX, &LogicCreator::OnEnChangeRequirementSetEditbox)
	ON_EN_CHANGE(IDC_REWARD_KEY, &LogicCreator::OnEnChangeRewardKey)
	ON_BN_CLICKED(IDC_ADD_REQUIRED_KEY, &LogicCreator::OnBnClickedAddRequiredKey)
	ON_BN_CLICKED(IDC_REMOVE_REQUIRED_KEY, &LogicCreator::OnBnClickedRemoveRequiredKey)
	ON_EN_CHANGE(IDC_SEARCH_GROUPS_BOX, &LogicCreator::OnEnChangeSearchGroupsBox)
	ON_EN_CHANGE(IDC_SEARCH_GROUPED_BOX, &LogicCreator::OnEnChangeSearchGroupedBox)
	ON_EN_CHANGE(IDC_SEARCH_UNGROUPED_BOX, &LogicCreator::OnEnChangeSearchUngroupedBox)
	ON_EN_CHANGE(IDC_ASSOCIATEDWARP, &LogicCreator::OnEnChangeAssociatedwarp)
	ON_EN_CHANGE(IDC_DEPENDENT_SHUFFLEGROUP, &LogicCreator::OnEnChangeDependentShufflegroup)
	ON_EN_CHANGE(IDC_SPECIAL_TAG, &LogicCreator::OnEnChangeSpecialTag)
	ON_BN_CLICKED(IDOK, &LogicCreator::OnBnClickedOk)
	ON_CBN_EDITCHANGE(IDC_DEPENDENT_GROUP_SELECT, &LogicCreator::OnEditchangeDependentGroupSelect)
	ON_CBN_EDITCHANGE(IDC_REQUIRED_MOVE_SELECTION, &LogicCreator::OnEditchangeRequiredMoveSelection)
	ON_CBN_EDITCHANGE(IDC_REQUIRED_KEY_SELECTION, &LogicCreator::OnEditchangeRequiredKeySelection)
	ON_BN_CLICKED(IDC_INCIDENTAL_CHECK, &LogicCreator::OnBnClickedIncidentalCheck)
	ON_BN_CLICKED(IDC_BACK_BUTTON, &LogicCreator::OnBnClickedBackButton)
END_MESSAGE_MAP()
BOOL LogicCreator::OnInitDialog()
{
	
	CDialog::OnInitDialog();
	LogicGroups.clear();
	selectedGroup = -1;

	TooieRandoDlg* pParentDlg = (TooieRandoDlg*)GetParent();
	pParentDlg->LoadObjects(false);
	//pParentDlg->LoadMoves(false);

	UpdateUngroupedItemsList();
	UpdateRequiredMovesSelector();
	UpdateRequiredItemSelector();

	ungroupedObjectsList.InsertColumn(0, "Item Location Names", LVCFMT_LEFT, 350);
	ungroupedObjectsList.SetExtendedStyle(LVS_EX_FULLROWSELECT);
	ungroupedObjectsList.SetExtendedStyle(LVS_EX_GRIDLINES);

	objectsInGroupList.InsertColumn(0, "Item Location Names", LVCFMT_LEFT, 350);
	objectsInGroupList.SetExtendedStyle(LVS_EX_FULLROWSELECT);
	objectsInGroupList.SetExtendedStyle(LVS_EX_GRIDLINES);


	logicGroupsList.InsertColumn(0, "Group Names", LVCFMT_LEFT, 350);
	logicGroupsList.SetExtendedStyle(LVS_EX_FULLROWSELECT);
	logicGroupsList.SetExtendedStyle(LVS_EX_GRIDLINES);
	logicGroupsList.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);

	dependentGroupsList.InsertColumn(0, "Group Names", LVCFMT_LEFT, 350);
	dependentGroupsList.SetExtendedStyle(LVS_EX_FULLROWSELECT);
	dependentGroupsList.SetExtendedStyle(LVS_EX_GRIDLINES);

	requiredItemsList.InsertColumn(0, "Item", LVCFMT_LEFT, 100);
	requiredItemsList.InsertColumn(1, "Count", LVCFMT_LEFT, 100);
	requiredItemsList.SetExtendedStyle(LVS_EX_FULLROWSELECT);
	requiredItemsList.SetExtendedStyle(LVS_EX_GRIDLINES);

	requiredMovesList.InsertColumn(0, "Move Name", LVCFMT_LEFT, 350);
	requiredMovesList.SetExtendedStyle(LVS_EX_FULLROWSELECT);
	requiredMovesList.SetExtendedStyle(LVS_EX_GRIDLINES);

	requiredKeysList.InsertColumn(0, "Key Name", LVCFMT_LEFT, 350);
	requiredKeysList.SetExtendedStyle(LVS_EX_FULLROWSELECT);
	requiredKeysList.SetExtendedStyle(LVS_EX_GRIDLINES);

	return true;
}


void LogicCreator::OnLbnSelchangeLogicGroupList()
{
	// TODO: Add your control notification handler code here
}


void LogicCreator::OnBnClickedAddRequiredMove()
{
	if (requiredMoveSelector.GetCurSel() == -1)
		return;
	int ability = requiredMoveSelector.GetItemData(requiredMoveSelector.GetCurSel()); //Get the selected move id
	if (selectedGroup != -1 && LogicGroups.count(selectedGroup) > 0 && selectedRequirementSet != -1 && selectedRequirementSet < LogicGroups[selectedGroup].Requirements.size())
	{
		auto it = find(LogicGroups[selectedGroup].Requirements[selectedRequirementSet].RequiredAbilities.begin(), LogicGroups[selectedGroup].Requirements[selectedRequirementSet].RequiredAbilities.end(), ability);
		if (it == LogicGroups[selectedGroup].Requirements[selectedRequirementSet].RequiredAbilities.end())
			LogicGroups[selectedGroup].Requirements[selectedRequirementSet].RequiredAbilities.push_back(ability);
	}
	UpdateRequiredMovesList();
	Savelogicfile(lastSavePath);
}


void LogicCreator::OnBnClickedRemoveRequiredMove()
{
	if (requiredMoveSelector.GetCurSel() == -1)
		return;
	int ability = requiredMoveSelector.GetItemData(requiredMoveSelector.GetCurSel()); //Get the selected move id
	if (selectedGroup != -1 && LogicGroups.count(selectedGroup) > 0 && selectedRequirementSet != -1 && selectedRequirementSet < LogicGroups[selectedGroup].Requirements.size())
	{
		auto it = find(LogicGroups[selectedGroup].Requirements[selectedRequirementSet].RequiredAbilities.begin(), LogicGroups[selectedGroup].Requirements[selectedRequirementSet].RequiredAbilities.end(), ability);
		if (it != LogicGroups[selectedGroup].Requirements[selectedRequirementSet].RequiredAbilities.end())
			LogicGroups[selectedGroup].Requirements[selectedRequirementSet].RequiredAbilities.erase(it);
	}
	UpdateRequiredMovesList();
	Savelogicfile(lastSavePath);
}


void LogicCreator::OnBnClickedAddRequiredItem()
{
	if (requiredItemSelector.GetCurSel() == -1)
		return;
	if (selectedGroup != -1 && LogicGroups.count(selectedGroup) > 0 && selectedRequirementSet != -1 && selectedRequirementSet < LogicGroups[selectedGroup].Requirements.size())
	{

		CString value;
		requiredItemSelector.GetWindowTextA(value);
		auto Collectible = GetCollectibleFromName(value.GetString());
		if (Collectible.Id == -1)
		{
			MessageBox("Failed to Get Collectable Id from Name " + value);
			return;
		}
		auto it = find(LogicGroups[selectedGroup].Requirements[selectedRequirementSet].RequiredItems.begin(), LogicGroups[selectedGroup].Requirements[selectedRequirementSet].RequiredItems.end(), Collectible.Id);
		if (it == LogicGroups[selectedGroup].Requirements[selectedRequirementSet].RequiredItems.end())
		{			
			LogicGroups[selectedGroup].Requirements[selectedRequirementSet].RequiredItems.push_back(Collectible.Id);

			CString inputText;
			numRequiredItemsBox.GetWindowText(inputText);
			char* p;
			int itemAmount = strtol(inputText.GetString(), &p, 10);
			LogicGroups[selectedGroup].Requirements[selectedRequirementSet].RequiredItemsCount.push_back(itemAmount);
		}
		else
		{
			CString inputText;
			numRequiredItemsBox.GetWindowText(inputText);
			char* p;
			int itemAmount = strtol(inputText.GetString(), &p, 10);
			LogicGroups[selectedGroup].Requirements[selectedRequirementSet].RequiredItemsCount[it - LogicGroups[selectedGroup].Requirements[selectedRequirementSet].RequiredItems.begin()] = itemAmount;
		}
	}
	UpdateRequiredItemsList();
	Savelogicfile(lastSavePath);
}


void LogicCreator::OnBnClickedRemoveRequiredItem()
{
	if (requiredItemSelector.GetCurSel() == -1)
		return;
	if (selectedGroup != -1 && LogicGroups.count(selectedGroup) > 0 && selectedRequirementSet != -1 && selectedRequirementSet < LogicGroups[selectedGroup].Requirements.size())
	{
		CString value;
		requiredItemSelector.GetWindowTextA(value);
		auto Collectible = GetCollectibleFromName(value.GetString());
		if (Collectible.Id == -1)
		{
			MessageBox("Failed to Get Collectable Id from Name " + value);
			return;
		}
		auto it = find(LogicGroups[selectedGroup].Requirements[selectedRequirementSet].RequiredItems.begin(), LogicGroups[selectedGroup].Requirements[selectedRequirementSet].RequiredItems.end(), Collectible.Id);
		if (it == LogicGroups[selectedGroup].Requirements[selectedRequirementSet].RequiredItems.end())
		{
			
		}
		else
		{
			int foundIndex = it - LogicGroups[selectedGroup].Requirements[selectedRequirementSet].RequiredItems.begin();
			LogicGroups[selectedGroup].Requirements[selectedRequirementSet].RequiredItems.erase(it);
			LogicGroups[selectedGroup].Requirements[selectedRequirementSet].RequiredItemsCount.erase(LogicGroups[selectedGroup].Requirements[selectedRequirementSet].RequiredItemsCount.begin() + foundIndex);
		}
	}
	UpdateRequiredItemsList();
	Savelogicfile(lastSavePath);
}


void LogicCreator::OnBnClickedRemoveDependent()
{
	if (dependentGroupSelector.GetCurSel() == -1)
		return;
	if (selectedGroup != -1 && LogicGroups.count(selectedGroup) > 0)
	{
		int selectedGroupID = dependentGroupSelector.GetItemData(dependentGroupSelector.GetCurSel());
		auto it = std::find(LogicGroups[selectedGroup].dependentGroupIDs.begin(), LogicGroups[selectedGroup].dependentGroupIDs.end(), selectedGroupID);
		if(it != LogicGroups[selectedGroup].dependentGroupIDs.end())
			LogicGroups[selectedGroup].dependentGroupIDs.erase(it);
	}
	UpdateDependentGroupList();
	Savelogicfile(lastSavePath);
}


void LogicCreator::OnBnClickedAddDependent()
{
	if (dependentGroupSelector.GetCurSel() == -1)
		return;
	if (selectedGroup != -1 && LogicGroups.count(selectedGroup) > 0)
	{
		int selectedGroupID = dependentGroupSelector.GetItemData(dependentGroupSelector.GetCurSel());
		auto it = std::find(LogicGroups[selectedGroup].dependentGroupIDs.begin(), LogicGroups[selectedGroup].dependentGroupIDs.end(), selectedGroupID);
		if (it == LogicGroups[selectedGroup].dependentGroupIDs.end())
			LogicGroups[selectedGroup].dependentGroupIDs.push_back(selectedGroupID);
	}
	UpdateDependentGroupList();
	Savelogicfile(lastSavePath);
	
}


void LogicCreator::OnLbnSelchangeObjectInGroupList()
{
	// TODO: Add your control notification handler code here
}


void LogicCreator::OnLbnSelchangeUngroupedList()
{
	// TODO: Add your control notification handler code here
}


void LogicCreator::OnBnClickedCreateNewGroup()
{
	selectedGroup = -1;
	CString newGroupName;
	groupNameBox.GetWindowText(newGroupName);
	groupNameBox.SetWindowTextA("");

	LogicGroup group;
	group.GroupName = (newGroupName)+"_Copy";
	LogicGroups[group.GroupID]=(group);
	UpdateGroupList();
	Savelogicfile(lastSavePath);
}


void LogicCreator::OnBnClickedDeleteGroup()
{
	if (selectedGroup != -1 && LogicGroups.count(selectedGroup) > 0)
	{
		LogicGroups.erase(selectedGroup);
		UpdateGroupList();
		selectedGroup = -1;
		UpdateRequirementSelector();
		UpdateUngroupedItemsList();
		UpdateGroupedItemsList();
		UpdateDependentGroupList();
		UpdateRequiredItemsList();
		UpdateRequiredMovesList();
		Savelogicfile(lastSavePath);
	}
}

void LogicCreator::UpdateGroupList()
{
	logicGroupsList.DeleteAllItems();
	LogicGroupIndices.clear();
	for (auto const& kv : LogicGroups)
	{
		int key = kv.first;
		LogicGroup group = kv.second;
		CString searchTerm;
		groupSearchBox.GetWindowTextA(searchTerm);
		if (searchTerm.IsEmpty()|| group.GroupName.find(searchTerm.GetString()) != std::string::npos)
		{
			LogicGroupIndices.push_back(group.GroupID);
			AddElementToListCntrl(logicGroupsList, group.GroupName);
		}
	}
	UpdateGroupSelector();
}

void LogicCreator::UpdateDependentGroupList()
{
	addDependentGroupButton.EnableWindow(selectedGroup != -1);
	removeDependentGroupButton.EnableWindow(selectedGroup != -1);
	dependentGroupsList.DeleteAllItems();
	if (selectedGroup != -1 && LogicGroups.count(selectedGroup) > 0)
	{
		bool foundNull = false;
		std::vector<int> newDependentGroupIds;

		for (int i = 0; i < LogicGroups[selectedGroup].dependentGroupIDs.size(); i++)
		{
			LogicGroup logicGroup = GetLogicGroupFromId(LogicGroups[selectedGroup].dependentGroupIDs[i]);
			if (logicGroup.GroupID != -1)
			{
				newDependentGroupIds.push_back(LogicGroups[selectedGroup].dependentGroupIDs[i]);
				std::string groupName = logicGroup.GroupName;
				AddElementToListCntrl(dependentGroupsList, groupName);
			}
			else
				foundNull = true;
		}
		if (foundNull)//If there isn't a group associated with a dependentgroupId set to a list of all of the ids that could be verified
		{
			LogicGroups[selectedGroup].dependentGroupIDs = newDependentGroupIds;
		}
	}
	Savelogicfile(lastSavePath);
}

void LogicCreator::UpdateGroupSelector()
{
	int size = dependentGroupSelector.GetCount();
	for (int i = 0; i < size; i++) {
		dependentGroupSelector.DeleteString(0);
	}
	CString cStr;
	CWnd* Pfield = GetDlgItem(IDC_DEPENDENT_GROUP_SELECT);
	Pfield->GetWindowText(cStr);

	for (auto const& kv : LogicGroups)
	{
		int key = kv.first;
		if (kv.second.GroupName.find(cStr) != std::string::npos)
		{
			dependentGroupSelector.AddString(kv.second.GroupName.c_str());
			dependentGroupSelector.SetItemData(dependentGroupSelector.GetCount() - 1, kv.first);
		}
	}
}

/// <summary>
/// Try and Select a logic group to edit
/// </summary>
/// <param name="pNMHDR"></param>
/// <param name="pResult"></param>
void LogicCreator::OnDblclkLogicGroupList(NMHDR* pNMHDR, LRESULT* pResult)
{
	if (LogicGroups.size() > 0)
	{
		LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
		if ((int)pNMItemActivate->iItem != -1)
			SelectGroupByIndex(LogicGroupIndices[pNMItemActivate->iItem]);
		else
			SelectGroupByIndex(-1);
	}
	
	
	*pResult = 0;
}


void LogicCreator::OnEnChangeGroupNameEditBox()
{
	if (selectedGroup != -1 && LogicGroups.count(selectedGroup) > 0)
	{
		CString newGroupName;
		groupNameBox.GetWindowText(newGroupName);
		LogicGroups[selectedGroup].GroupName = newGroupName.GetString();
		UpdateGroupList();
		Savelogicfile(lastSavePath);
	}
}


void LogicCreator::OnDblclkUngroupedList(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
	int selectedObject = pNMItemActivate->iItem;
	if (UngroupedObjects.size() > selectedObject && selectedGroup != -1 && LogicGroups.count(selectedGroup) > 0)
	{
		LogicGroups[selectedGroup].objectIDsInGroup.push_back(UngroupedObjects[selectedObject]->RandoObjectID);
		UpdateUngroupedItemsList();
		UpdateGroupedItemsList();
	}
	*pResult = 0;
	Savelogicfile(lastSavePath);
}

void LogicCreator::SelectGroupByPointer(LogicGroup* selectedLogicGroup)
{
	for (auto const& kv : LogicGroups)
	{
		int key = kv.first;
		LogicGroup group = kv.second;
		if (selectedLogicGroup == &kv.second)
		{
			SelectGroupByIndex(kv.second.GroupID);
		}
	}
}

void LogicCreator::SelectGroupByIndex(int newSelection, bool save)
{
	if(LogicGroups.count(newSelection)>0)
	{
		if (save)
		{
			if (LogicGroups.count(selectedGroup) > 0)
			{
				previousGroups.push_back(selectedGroup);
			}
		}
		selectedGroup = newSelection;
	}
	if (selectedGroup != -1 && LogicGroups.count(selectedGroup) > 0)
	{
		groupNameBox.SetWindowTextA(LogicGroups[selectedGroup].GroupName.c_str());
	}
	UpdateRewardKey();
	RequirementSetSelector(0);
	UpdateIncidentalCheck();
	UpdateRequirementSelector();
	UpdateDependentGroupList();
	UpdateGroupedItemsList();
	UpdateRequiredItemsList();
	UpdateRequiredMovesList();
	UpdateRequiredKeyList();
	UpdateAssociatedWarp();
	UpdateShuffleGroup();
	UpdateSpecialTag();
}

void LogicCreator::OnDblclkObjectInGroupList(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
	int selectedObject = pNMItemActivate->iItem;
	if (selectedGroup != -1 && LogicGroups.count(selectedGroup) > 0 && selectedObject< groupedObjects.size())
	{
		LogicGroups[selectedGroup].objectIDsInGroup.erase(std::remove(LogicGroups[selectedGroup].objectIDsInGroup.begin(), LogicGroups[selectedGroup].objectIDsInGroup.end(), groupedObjects[selectedObject]->RandoObjectID), LogicGroups[selectedGroup].objectIDsInGroup.end());
		UpdateUngroupedItemsList();
		UpdateGroupedItemsList();
	}
	*pResult = 0;
	Savelogicfile(lastSavePath);
}

void LogicCreator::UpdateUngroupedItemsList()
{
	TooieRandoDlg* pParentDlg = (TooieRandoDlg*)GetParent();
	ungroupedObjectsList.DeleteAllItems();
	UngroupedObjects.clear();
	for(int i = 0; i< pParentDlg->RandomizedObjects.size();i++)
	{
		CString searchTerm;
		ungroupedSearchBox.GetWindowTextA(searchTerm);
		if (searchTerm.IsEmpty() || pParentDlg->RandomizedObjects[i].LocationName.find(searchTerm.GetString()) != std::string::npos)
		{
			LogicGroup foundGroup = GetLogicGroupContainingObjectId(pParentDlg->RandomizedObjects[i].RandoObjectID,LogicGroups);
			if (foundGroup.GroupID == -1)
			{
				UngroupedObjects.push_back(&pParentDlg->RandomizedObjects[i]);
			}
		}
	}

	for (int i = 0; i < UngroupedObjects.size(); i++)
	{
		AddElementToListCntrl(ungroupedObjectsList, UngroupedObjects[i]->LocationName.c_str());
	}
}

/// <summary>
/// Updates the ui list and the pointer vector pointing to the objects in the group
/// </summary>
void LogicCreator::UpdateGroupedItemsList()
{
	TooieRandoDlg* pParentDlg = (TooieRandoDlg*)GetParent();
	objectsInGroupList.DeleteAllItems();
	if (selectedGroup != -1 && LogicGroups.count(selectedGroup) > 0)
	{
		groupedObjects.clear();
		for (int i = 0; i < pParentDlg->RandomizedObjects.size(); i++)
		{
			LogicGroup foundGroup = GetLogicGroupContainingObjectId(pParentDlg->RandomizedObjects[i].RandoObjectID,LogicGroups);
			if (foundGroup.GroupID != -1 && foundGroup.GroupID == LogicGroups[selectedGroup].GroupID)
			{
				CString searchTerm;
				groupedSearchBox.GetWindowTextA(searchTerm);
				if (searchTerm.IsEmpty() || pParentDlg->RandomizedObjects[i].LocationName.find(searchTerm.GetString()) != std::string::npos)
				{
					groupedObjects.push_back(&pParentDlg->RandomizedObjects[i]);
				}
			}
		}

		for (int i = 0; i < groupedObjects.size(); i++)
		{
			AddElementToListCntrl(objectsInGroupList, groupedObjects[i]->LocationName.c_str());
		}
	}
}

void LogicCreator::UpdateRequiredItemsList()
{
	addRequiredItemButton.EnableWindow(selectedGroup != -1);
	removeRequiredItemButton.EnableWindow(selectedGroup != -1);
	TooieRandoDlg* pParentDlg = (TooieRandoDlg*)GetParent();
	requiredItemsList.DeleteAllItems();
	if (selectedGroup != -1 && LogicGroups.count(selectedGroup)>0 && selectedRequirementSet != -1 && selectedRequirementSet < LogicGroups[selectedGroup].Requirements.size())
	{
		for (int i = 0; i < LogicGroups[selectedGroup].Requirements[selectedRequirementSet].RequiredItems.size(); i++)
		{
			LVITEM lv;
			lv.iItem = requiredItemsList.GetItemCount();
			lv.iSubItem = 0;
			lv.pszText = "optionName";
			lv.mask = LVIF_TEXT;

			int item = requiredItemsList.InsertItem(&lv);
			
			requiredItemsList.SetItemText(item, 0, GetCollectibleFromCollectibleId(LogicGroups[selectedGroup].Requirements[selectedRequirementSet].RequiredItems[i]).Name.c_str());
			CString itemAmount;
			itemAmount.Format("%d", LogicGroups[selectedGroup].Requirements[selectedRequirementSet].RequiredItemsCount[i]);
			requiredItemsList.SetItemText(item, 1, itemAmount);
		}
	}
}
std::string getMoveNameFromAbility(int ability)
{
	auto findObject = [ability](const auto& object) {return object.first == ability; };
	auto it = std::find_if(Moves.begin(), Moves.end(), findObject);
	if (it != Moves.end())
		return Moves[it-Moves.begin()].second;
	else
		return "NULL COULD NOT FIND";
}
void LogicCreator::UpdateRequiredMovesList()
{
	addRequiredMoveButton.EnableWindow(selectedGroup != -1);
	removeRequiredMoveButton.EnableWindow(selectedGroup != -1);
	requiredMovesList.DeleteAllItems();
	if (selectedGroup != -1 && LogicGroups.count(selectedGroup) > 0 && selectedRequirementSet != -1 && selectedRequirementSet < LogicGroups[selectedGroup].Requirements.size())
	{
		for (int i = 0; i < LogicGroups[selectedGroup].Requirements[selectedRequirementSet].RequiredAbilities.size(); i++)
		{
			CString str;
			str.Format("%s", getMoveNameFromAbility(LogicGroups[selectedGroup].Requirements[selectedRequirementSet].RequiredAbilities[i]).c_str());
			
			AddElementToListCntrl(requiredMovesList, str.GetString());
		}
	}
}
//Update the move selector
void LogicCreator::UpdateRequiredMovesSelector()
{
	int size = requiredMoveSelector.GetCount();
	for (int i = 0; i < size; i++) {
		requiredMoveSelector.DeleteString(0);
	}
	CString cStr;
	CWnd* Pfield = GetDlgItem(IDC_REQUIRED_MOVE_SELECTION);
	Pfield->GetWindowText(cStr);

	for (int i = 0; i < Moves.size(); i++)
	{
		if (Moves[i].second.find(cStr) != std::string::npos)
		{
			requiredMoveSelector.AddString(Moves[i].second.c_str());
			requiredMoveSelector.SetItemData(requiredMoveSelector.GetCount()-1,Moves[i].first);
		}
	}
}

void LogicCreator::UpdateRequiredItemSelector()
{
	TooieRandoDlg* pParentDlg = (TooieRandoDlg*)GetParent();

	requiredItemSelector.ResetContent();
	for (auto& collectable: Collectables)
	{
		requiredItemSelector.AddString(collectable.Name.c_str());
	}
}

LogicGroup LogicCreator::GetLogicGroupFromId(int groupID)
{
	for (auto const& kv : LogicGroups)
	{
		int key = kv.first;
		LogicGroup group = kv.second;
		if (groupID == group.GroupID)
			return group;
	}
	return LogicGroup(-1);
}

void LogicCreator::OnBnClickedLoadlogicfilebutton()
{
	CString fileOpen;
	CFileDialog m_ldFile(TRUE, NULL, "LogicFile.txt", OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, "Logic (*.txt)|*.txt|", this);
	int didRead = m_ldFile.DoModal();
	if ((didRead == IDCANCEL) || (m_ldFile.GetPathName() == ""))
		return;

	if (didRead == FALSE)
		return;

	fileOpen=m_ldFile.GetPathName();
	lastSavePath = m_ldFile.GetPathName();
	LogicGroup::LoadLogicGroupsFromFile(LogicGroups, fileOpen);

	selectedGroup = -1;
	requirementSetNameBox.SetWindowTextA("");
	UpdateGroupList();
	UpdateDependentGroupList();
	UpdateGroupedItemsList();
	UpdateUngroupedItemsList();
	UpdateRequiredItemsList();
	UpdateRequiredMovesList();
	UpdateRequirementSelector();

	UpdateGroupSelector();
	UpdateRequiredMovesSelector();
	UpdateRequiredItemSelector();
	UpdateIncidentalCheck();
	UpdateRequiredKeySelector();
	UpdateRequiredKeyList();
	UpdateRewardKey();
	UpdateAssociatedWarp();
	UpdateShuffleGroup();
	UpdateSpecialTag();
}


void LogicCreator::OnBnClickedSavelogicfilebutton()
{
	CFileDialog m_svFile(FALSE, NULL, ("LogicFile.txt"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, "OUT Logic (*.txt)|*.txt|", this);

	int isFileOpened2 = m_svFile.DoModal();

	if (isFileOpened2 == IDCANCEL)
		return;

	if (m_svFile.GetFileName() == "")
		return;
	lastSavePath = m_svFile.GetPathName();
	Savelogicfile(lastSavePath);
}


void LogicCreator::Savelogicfile(CString filepath)
{
	if (filepath.IsEmpty() == true)
		return;
	FILE* outFile = fopen(filepath, "wb");
	if (outFile == NULL)
	{
		MessageBox("Cannot open output file");
		return;
	}

	for (auto const& kv : LogicGroups)
	{
		int key = kv.first;
		LogicGroup group = kv.second;
		fprintf(outFile, "GroupId:%x,", group.GroupID);
		std::string Requirements;
		Requirements.append("Requirements:[");
		for (int j = 0; j < group.Requirements.size(); j++)
		{
			Requirements.append("{SetName:\"");
			Requirements.append(group.Requirements[j].SetName);
			Requirements.append("\",");
			if (group.Requirements[j].RequiredAbilities.size() > 0)
			{
				Requirements.append("RequiredMoves:[");
				Requirements.append(intVectorToString(group.Requirements[j].RequiredAbilities, ","));
				Requirements.append("],");
			}
			if (group.Requirements[j].RequiredItems.size() > 0)
			{
				Requirements.append("RequiredItem:[");
				std::vector<std::string> items;
				for (auto& required : group.Requirements[j].RequiredItems)
				{
					items.push_back(GetCollectibleFromCollectibleId(required).Name);
				}
				Requirements.append(stringVectorToString(items, ","));
				Requirements.append("],RequiredItemCounts:[");
				Requirements.append(intVectorToString(group.Requirements[j].RequiredItemsCount, ","));
				Requirements.append("],");
			}
			if (group.Requirements[j].RequiredKeys.size() > 0)
			{
				Requirements.append("RequiredKeys:[");
				Requirements.append(stringVectorToString(group.Requirements[j].RequiredKeys, ","));
				Requirements.append("],");
			}
			if (group.Requirements[j].Incidental)
			{
				Requirements.append("Incidental:True,");
			}
			Requirements.append("}");
			if (j != group.Requirements.size() - 1)
				Requirements.append(",");
		}

		Requirements.append("],");
		fprintf(outFile, "%s", Requirements.c_str());
		if (!group.key.empty())
		{
			fprintf(outFile, "RewardKey:\"%s\",", group.key.c_str());
		}
		if (group.containedMove != -1)
		{
			fprintf(outFile, "ContainedMove:%X,", group.containedMove);
		}
		if (group.DependentShuffleGroup > 0)
		{
			fprintf(outFile, "DependentShuffleGroup:%X,", group.DependentShuffleGroup);
		}

		if (group.SpecialTag.size() > 0)
		{
			fprintf(outFile, "SpecialTag:%s,", group.SpecialTag.c_str());
		}

		if (group.AssociatedWarp > 0)
		{
			fprintf(outFile, "AssociatedWarp:%X,", group.AssociatedWarp);
		}

		if (group.dependentGroupIDs.size() > 0)
		{
			fprintf(outFile, "DependentGroups:[%s],", intVectorToString(group.dependentGroupIDs, ",").c_str());
		}
		fprintf(outFile, "GroupName:\"%s\",", group.GroupName.c_str());
		if (group.objectIDsInGroup.size() > 0)
		{
			fprintf(outFile, "ObjectsInGroup:[%s],", intVectorToString(group.objectIDsInGroup, ",").c_str());
		}
		fprintf(outFile,"\n");
	}
	fclose(outFile);
}

/// <summary>
/// Used to edit the randomizer addresses file en mass not really used but I'm keeping it here in case I need to do it again
/// </summary>
void LogicCreator::SaveRandomizerObjectEdits()
{
	std::vector<std::string> fileLines;
	std::ifstream myfile(RandomizerAddressesFile);
	std::string line;
	try {
		if (!myfile.is_open()) {
			throw std::runtime_error("Error: Could not open the file for Randomizer Addresses");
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
	bool isJustScript = false; //Whether the next line should be treated as a new object or another script to add
	while (std::getline(myfile, line)) // Read each line from the file
	{
		fileLines.push_back(line);
	}
	int objectID = 0;

	TooieRandoDlg* pParentDlg = (TooieRandoDlg*)GetParent();

	FILE* outFile = fopen("RandomizerAddresses1.txt", "wb");
	if (outFile == NULL)
	{
		MessageBox("Cannot open output file");
		return;
	}
	for (int i = 0; i < fileLines.size(); i++)
	{	
		std::string ObjectID = GetStringAfterTag(fileLines[i], "ObjectId:", ",");
		if (fileLines[i][0] != '/'&& fileLines[i][0] != '*' && ObjectID.size() == 0)
		{
			char str[500];
			std::string ItemTag = "";
			int itemAmount = 1;
			switch (pParentDlg->RandomizedObjects[objectID].Data.ItemID)
			{
				case 0x1F6:
					ItemTag = "Jiggy";
					break;
				case 0x1F5:
					ItemTag = "Jinjo";
					break;
				case 0x1F8:
					ItemTag = "Glowbo";
					break;
				case 0x021B:
					ItemTag = "Mega Glowbo";
					break;
				case 0x01F7:
					ItemTag = "Honeycomb";
					break;
				case 0x0201:
					ItemTag = "Cheato Page";
					break;
				case 0x029D:
					ItemTag = "Doubloon";
					break;
				case 0x4E6:
					ItemTag = "Ticket";
					break;
				case 0x2B3:
					ItemTag = "Jade Totem";
					break;
				case 0x4BA:
					ItemTag = "Boggy Fish";
					break;
				case 0x1D7:
					ItemTag = "Note Nest";
					itemAmount = 5;
					break;
				case 0x1D8:
					ItemTag = "Treble Clef";
					itemAmount = 20;
					break;
			}

			sprintf(str, "%sObjectId:%d,ItemTag:\"%s\",ItemAmount:%d,", fileLines[i].c_str(), objectID, ItemTag.c_str(), itemAmount);
			objectID++;
			fileLines[i] = str;
		}
		fwrite(fileLines[i].c_str(), 1, strlen(fileLines[i].c_str()), outFile);
		fwrite("\n", 1, 1, outFile);
	}

	fclose(outFile);
}

LogicGroup LogicCreator::GetLogicGroupContainingObjectId(int objectID, std::map<int,LogicGroup>& logicGroups)
{
	for (auto const& kv : LogicGroups)
	{
		int key = kv.first;
		LogicGroup group = kv.second;
		for (int j = 0; j < group.objectIDsInGroup.size(); j++)
		{
			if (group.objectIDsInGroup[j] == objectID)
				return group;
		}
	}
	return LogicGroup(-1);
}

LogicGroup LogicCreator::GetLogicGroupContainingMoveId(int moveID, std::map<int, LogicGroup>& logicGroups)
{
	for (auto const& kv : LogicGroups)
	{
		int key = kv.first;
		LogicGroup group = kv.second;
		if (group.containedMove == moveID)
			return group;
	}
	return LogicGroup(-1);
}

void LogicCreator::OnDblclkDependentGroupList(NMHDR* pNMHDR, LRESULT* pResult)
{
	if (LogicGroups.size() > 0 && selectedGroup != -1 && LogicGroups.count(selectedGroup) > 0)
	{
		LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
		if ((int)pNMItemActivate->iItem != -1)
			SelectGroupByIndex(LogicGroups[selectedGroup].dependentGroupIDs[pNMItemActivate->iItem]);
	}
	*pResult = 0;
}


void LogicCreator::OnBnClickedCreateNewRequirementSet()
{
	if (selectedGroup != -1 && LogicGroups.count(selectedGroup) > 0)
	{
		CString name;
		LogicGroup::RequirementSet requirement;
		requirementSetNameBox.GetWindowTextA(name);
		requirement.SetName = (std::string)(name.GetString())+"_copy";
		LogicGroups[selectedGroup].Requirements.push_back(requirement);
	}
	RequirementSetSelector(0);
	UpdateRequirementSelector();
	UpdateRequiredItemsList();
	UpdateRequiredMovesList();
	Savelogicfile(lastSavePath);
}


void LogicCreator::OnBnClickedDeleteRequirementset()
{
	if (selectedGroup != -1 && LogicGroups.count(selectedGroup) > 0)
	{
		CString name;
		requirementSetSelector.GetWindowTextA(name);

		LogicGroups[selectedGroup].Requirements.erase(LogicGroups[selectedGroup].Requirements.begin() + requirementSetSelector.GetCurSel());

	}
	RequirementSetSelector(0);
	UpdateRequirementSelector();
	UpdateRequiredItemsList();
	UpdateRequiredMovesList();
	Savelogicfile(lastSavePath);
}

void LogicCreator::UpdateRequirementSelector()
{
	requirementSetSelector.EnableWindow(selectedGroup != -1);
	addRequirementSetButton.EnableWindow(selectedGroup != -1);
	deleteRequirementSetButton.EnableWindow(selectedGroup != -1);
	requirementSetNameBox.EnableWindow(selectedGroup != -1);

	requirementSetSelector.ResetContent();
	if (selectedGroup != -1 && LogicGroups.count(selectedGroup) > 0)
	{
		for (int i = 0; i < LogicGroups[selectedGroup].Requirements.size(); i++)
		{
			requirementSetSelector.AddString(LogicGroups[selectedGroup].Requirements[i].SetName.c_str());
		}
		if (selectedRequirementSet != -1)
		{
			requirementSetSelector.SetCurSel(selectedRequirementSet);
		}
	}
}

void LogicCreator::OnCbnSelchangeRequirementSelector()
{
	if (selectedGroup != -1 && LogicGroups.count(selectedGroup) > 0 && requirementSetSelector.GetCurSel() != -1)
	{
		RequirementSetSelector(requirementSetSelector.GetCurSel());
		UpdateRequiredItemsList();
		UpdateRequiredMovesList();
		UpdateRequiredKeyList();
		UpdateIncidentalCheck();
	}
}


void LogicCreator::OnDblclkRequirementSelector()
{
	requirementSetNameBox.SetWindowTextA(LogicGroups[selectedGroup].Requirements[selectedRequirementSet].SetName.c_str());
}


void LogicCreator::OnEnChangeRequirementSetEditbox()
{
	if (selectedGroup != -1 && LogicGroups.count(selectedGroup) > 0 && selectedRequirementSet != -1 && LogicGroups[selectedGroup].Requirements.size()>0)
	{
		CString name;
		requirementSetNameBox.GetWindowTextA(name);
		LogicGroups[selectedGroup].Requirements[selectedRequirementSet].SetName = name.GetString();
	}
	Savelogicfile(lastSavePath);
	UpdateRequirementSelector();
}

void LogicCreator::RequirementSetSelector(int setToSelect)
{
	requirementSetNameBox.EnableWindow(selectedGroup != -1);
	if (selectedGroup != -1 && LogicGroups.count(selectedGroup) > 0 && setToSelect !=-1 && setToSelect < LogicGroups[selectedGroup].Requirements.size())
	{

		selectedRequirementSet = setToSelect;
		requirementSetNameBox.SetWindowTextA(LogicGroups[selectedGroup].Requirements[selectedRequirementSet].SetName.c_str());
	}
}

void LogicCreator::OnEnChangeRewardKey()
{
	if (selectedGroup != -1 && LogicGroups.count(selectedGroup) > 0)
	{
		CString name;
		keyRewardBox.GetWindowTextA(name);
		LogicGroups[selectedGroup].key = name.GetString();
		Savelogicfile(lastSavePath);
	}
	UpdateRequiredKeySelector();
}
void LogicCreator::UpdateRequiredKeySelector()
{

	int size = requiredKeySelector.GetCount();
	for (int i = 0; i < size; i++) {
		requiredKeySelector.DeleteString(0);
	}
	CString cStr;
	CWnd* Pfield = GetDlgItem(IDC_REQUIRED_KEY_SELECTION);
	Pfield->GetWindowText(cStr);

	for (auto const& kv : LogicGroups)
	{
		int key = kv.first;
		
		const LogicGroup& group = kv.second;
		int found = requiredKeySelector.FindString(0, group.key.c_str());

		if (found == -1 && !group.key.empty() && group.key.find(cStr) != std::string::npos)
		{
			requiredKeySelector.AddString(group.key.c_str());
			requiredKeySelector.SetItemData(requiredKeySelector.GetCount() - 1, kv.first);
		}
		for (auto const& requirement : group.Requirements)
		{
			for (auto const& key : requirement.RequiredKeys)
			{
				int found = requiredKeySelector.FindString(0, key.c_str());
				if (found == -1)
				{
					requiredKeySelector.AddString(key.c_str());
				}
			}
		}
	}
}

void LogicCreator::UpdateRequiredKeyList()
{
	addRequiredKeyButton.EnableWindow(selectedGroup != -1);
	removeRequiredKeyButton.EnableWindow(selectedGroup != -1);
	requiredKeysList.DeleteAllItems();
	if (selectedGroup != -1 && LogicGroups.count(selectedGroup) > 0)
	{
		TooieRandoDlg* pParentDlg = (TooieRandoDlg*)GetParent();
		if (selectedGroup != -1 && LogicGroups.count(selectedGroup) > 0 && selectedRequirementSet != -1 && selectedRequirementSet < LogicGroups[selectedGroup].Requirements.size())
		{
			for(const auto& key: LogicGroups[selectedGroup].Requirements[selectedRequirementSet].RequiredKeys)
			{
				LVITEM lv;
				lv.iItem = requiredKeysList.GetItemCount();
				lv.iSubItem = 0;
				lv.pszText = "optionName";
				lv.mask = LVIF_TEXT;

				int item = requiredKeysList.InsertItem(&lv);

				requiredKeysList.SetItemText(item, 0, key.c_str());
				CString itemAmount;
				itemAmount.Format("%d", key);
				requiredKeysList.SetItemText(item, 1, itemAmount);
			}
		}
	}
}

void LogicCreator::UpdateRewardKey()
{
	keyRewardBox.EnableWindow(selectedGroup != -1);

	if (selectedGroup != -1 && LogicGroups.count(selectedGroup) > 0)
	{
		keyRewardBox.SetWindowTextA(LogicGroups[selectedGroup].key.c_str());
	}
	else
	{
		keyRewardBox.SetWindowTextA("");
	}
}

void LogicCreator::UpdateAssociatedWarp()
{
	if (selectedGroup != -1 && LogicGroups.count(selectedGroup) > 0)
	{
		CString warpStr;
		if (LogicGroups[selectedGroup].AssociatedWarp > 0)
		{
			warpStr.Format("%X", LogicGroups[selectedGroup].AssociatedWarp);
			associatedWarpBox.SetWindowTextA(warpStr);
		}
		else
		{
			associatedWarpBox.SetWindowTextA("");
		}
	}
	else
	{
		associatedWarpBox.SetWindowTextA("");
	}
}

void LogicCreator::UpdateShuffleGroup()
{
	if (selectedGroup != -1 && LogicGroups.count(selectedGroup) > 0)
	{
		CString shuffleStr;
		if (LogicGroups[selectedGroup].DependentShuffleGroup > 0)
		{
			shuffleStr.Format("%X", LogicGroups[selectedGroup].DependentShuffleGroup);
			shuffleGroupBox.SetWindowTextA(shuffleStr);
		}
		else
		{
			shuffleGroupBox.SetWindowTextA("");
		}
	}
	else
	{
		shuffleGroupBox.SetWindowTextA("");
	}
}

void LogicCreator::UpdateSpecialTag()
{
	if (selectedGroup != -1 && LogicGroups.count(selectedGroup) > 0)
	{
		specialTagBox.SetWindowTextA(LogicGroups[selectedGroup].SpecialTag.c_str());
	}
	else
	{
		specialTagBox.SetWindowTextA("");
	}
}

void LogicCreator::OnBnClickedAddRequiredKey()
{
	if (selectedGroup != -1 && LogicGroups.count(selectedGroup) > 0 && selectedRequirementSet != -1 && selectedRequirementSet < LogicGroups[selectedGroup].Requirements.size())
	{
		CString value;
		requiredKeySelector.GetWindowTextA(value);
		int found = requiredKeySelector.FindString(0, value);
		if (found == -1)
		{
			return;
		}
		

		auto it = find(LogicGroups[selectedGroup].Requirements[selectedRequirementSet].RequiredKeys.begin(), LogicGroups[selectedGroup].Requirements[selectedRequirementSet].RequiredKeys.end(), value.GetString());
		if (it == LogicGroups[selectedGroup].Requirements[selectedRequirementSet].RequiredKeys.end())
		{
			LogicGroups[selectedGroup].Requirements[selectedRequirementSet].RequiredKeys.push_back(value.GetString());
		}
	}
	UpdateRequiredKeyList();
	Savelogicfile(lastSavePath);
}


void LogicCreator::OnBnClickedRemoveRequiredKey()
{
	if (selectedGroup != -1 && LogicGroups.count(selectedGroup) > 0 && selectedRequirementSet != -1 && selectedRequirementSet < LogicGroups[selectedGroup].Requirements.size())
	{
		CString value;
		requiredKeySelector.GetWindowTextA(value);
		int found = requiredKeySelector.FindString(0, value);
		if (found == -1)
		{
			return;
		}
		auto it = find(LogicGroups[selectedGroup].Requirements[selectedRequirementSet].RequiredKeys.begin(), LogicGroups[selectedGroup].Requirements[selectedRequirementSet].RequiredKeys.end(), value.GetString());
		if (it != LogicGroups[selectedGroup].Requirements[selectedRequirementSet].RequiredKeys.end())
		{
			LogicGroups[selectedGroup].Requirements[selectedRequirementSet].RequiredKeys.erase(it);
		}
	}
	UpdateRequiredKeyList();
	Savelogicfile(lastSavePath);
}

void LogicCreator::OnEnChangeSearchGroupsBox()
{
	UpdateGroupList();
}


void LogicCreator::OnEnChangeSearchGroupedBox()
{
	UpdateGroupedItemsList();
}


void LogicCreator::OnEnChangeSearchUngroupedBox()
{
	UpdateUngroupedItemsList();
}

void LogicCreator::OnEnChangeAssociatedwarp()
{
	if (selectedGroup != -1 && LogicGroups.count(selectedGroup) > 0)
	{
		CString AssociatedWarpId;
		associatedWarpBox.GetWindowText(AssociatedWarpId);
		char* endPtr;
		if (strtol(AssociatedWarpId, &endPtr, 16) > 0)
		{
			LogicGroups[selectedGroup].AssociatedWarp = strtol(AssociatedWarpId, &endPtr, 16);
		}
		else
		{
			LogicGroups[selectedGroup].AssociatedWarp = -1;
		}
		Savelogicfile(lastSavePath);
	}
}

void LogicCreator::OnEnChangeDependentShufflegroup()
{
	if (selectedGroup != -1 && LogicGroups.count(selectedGroup) > 0)
	{
		CString shuffleGroupID;
		shuffleGroupBox.GetWindowText(shuffleGroupID);
		char* endPtr;
		if (strtol(shuffleGroupID, &endPtr, 16) > 0)
		{
			LogicGroups[selectedGroup].DependentShuffleGroup = strtol(shuffleGroupID, &endPtr, 16);
		}
		else
		{
			LogicGroups[selectedGroup].DependentShuffleGroup = -1;
		}
		Savelogicfile(lastSavePath);
	}
}

void LogicCreator::OnEnChangeSpecialTag()
{
	if (selectedGroup != -1 && LogicGroups.count(selectedGroup) > 0)
	{
		CString SpecialTag;
		specialTagBox.GetWindowText(SpecialTag);
		char* endPtr;
		LogicGroups[selectedGroup].SpecialTag = SpecialTag.GetString();

		Savelogicfile(lastSavePath);
	}
}

void LogicCreator::OnBnClickedOk()
{
}

void LogicCreator::OnEditchangeDependentGroupSelect()
{
	UpdateGroupSelector();
}

void LogicCreator::OnEditchangeRequiredMoveSelection()
{
	UpdateRequiredMovesSelector();
}

void LogicCreator::OnEditchangeRequiredKeySelection()
{
	UpdateRequiredKeySelector();
}

void LogicCreator::OnBnClickedIncidentalCheck()
{
	if (selectedGroup != -1 && LogicGroups.count(selectedGroup) > 0 && selectedRequirementSet != -1 && selectedRequirementSet < LogicGroups[selectedGroup].Requirements.size())
	{
		LogicGroups[selectedGroup].Requirements[selectedRequirementSet].Incidental = IncidentalCheckBox.GetCheck();
		Savelogicfile(lastSavePath);
	}
}

void LogicCreator::UpdateIncidentalCheck()
{
	if (selectedGroup != -1 && LogicGroups.count(selectedGroup) > 0 && selectedRequirementSet != -1 && selectedRequirementSet < LogicGroups[selectedGroup].Requirements.size())
	{
		IncidentalCheckBox.SetCheck(LogicGroups[selectedGroup].Requirements[selectedRequirementSet].Incidental);
	}
}

void LogicCreator::OnBnClickedBackButton()
{
	while (previousGroups.size() > 0 && LogicGroups.count(previousGroups.back()) == 0)
	{
		previousGroups.pop_back();
	}
	if (previousGroups.size() == 0)
		return;
	SelectGroupByIndex(previousGroups.back(),false);
	previousGroups.pop_back();
}
