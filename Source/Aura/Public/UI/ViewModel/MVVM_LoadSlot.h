// NP Game Developer

#pragma once

#include "CoreMinimal.h"
#include "MVVMViewModelBase.h"
#include "Game/UAuraSaveGameData.h"
#include "MVVM_LoadSlot.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FSetWidgetSwitcherIndex, int32, WidgetSwitcherIndex);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FEnableSelectSlotButton, bool, bEnable);

/**
 * 
 */
UCLASS()
class AURA_API UMVVM_LoadSlot : public UMVVMViewModelBase
{
	GENERATED_BODY()

public:
	/**
	 * This is used for init viewmodel only, should be removed later
	 * 
	 * Bind this to any widget's opacity property so viewmodel will be created when
	 * using PropertyPath for ViewModel's CreationType
	 */
	UPROPERTY(BlueprintReadWrite, FieldNotify)
	float Opacity = 1.0f;
	
	UPROPERTY()
	FString LoadSlotName;
	
	UPROPERTY()
	int32 SlotIndex;
	
	UPROPERTY()
	TEnumAsByte<ESaveSlotStatus> SlotStatus;
	
public: // FieldNotify Setter, Getter
	void SetPlayerName(const FString& InPlayerName);
	FString GetPlayerName() const {	return PlayerName; }
	void SetMapName(const FString& InMapName);
	FString GetMapName() const { return MapName; }
	
public:
	/**
	 * Delegate is called when widget switcher need to change index
	 */
	UPROPERTY(BlueprintAssignable)
	FSetWidgetSwitcherIndex SetWidgetSwitcherIndexDelegate;

	/**
	 * Delegate is called when save game slot's SelectSlot button need to be enabled or
	 * disabled
	 */
	UPROPERTY(BlueprintAssignable)
	FEnableSelectSlotButton EnableSelectSlotButtonDelegate;
	
public:
	void InitializeSlot();
	
public:
	/**
	 * Tell this slot to write data to SaveGameData
	 * @param SaveGameData 
	 */
	void WriteToSaveGameData(UAuraSaveGameData* SaveGameData) const;

	/**
	 * Tell this slot to read data from SaveGameData
	 * @param SaveGameData 
	 */
	void ReadFromSaveGameData(const UAuraSaveGameData* SaveGameData);
	
private:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, FieldNotify, Setter, Getter, meta=(AllowPrivateAccess))
	FString PlayerName;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, FieldNotify, Setter, Getter, meta=(AllowPrivateAccess))
	FString MapName;
};
