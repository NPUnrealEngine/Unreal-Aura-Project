// NP Game Developer


#include "UI/ViewModel/MVVM_LoadSlot.h"

void UMVVM_LoadSlot::SetPlayerName(const FString& InPlayerName)
{
	UE_MVVM_SET_PROPERTY_VALUE(PlayerName, InPlayerName);
}

void UMVVM_LoadSlot::SetMapName(const FString& InMapName)
{
UE_MVVM_SET_PROPERTY_VALUE(MapName, InMapName); 
}

void UMVVM_LoadSlot::InitializeSlot()
{
	const int32 WidgetSwitcherIndex = SlotStatus.GetValue();
	SetWidgetSwitcherIndexDelegate.Broadcast(WidgetSwitcherIndex);
}

void UMVVM_LoadSlot::WriteToSaveGameData(UAuraSaveGameData* SaveGameData) const
{
	SaveGameData->PlayerName = GetPlayerName();
	SaveGameData->SlotSatus = ESaveSlotStatus::Taken;
	SaveGameData->MapName = GetMapName();
}

void UMVVM_LoadSlot::ReadFromSaveGameData(const UAuraSaveGameData* SaveGameData)
{
	SlotStatus = SaveGameData->SlotSatus;
	SetPlayerName(SaveGameData->PlayerName);
	SetMapName(SaveGameData->MapName);
}
