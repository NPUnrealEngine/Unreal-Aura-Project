// NP Game Developer

#pragma once

#include "CoreMinimal.h"
#include "MVVMViewModelBase.h"
#include "Game/LoadMenuSaveGame.h"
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
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, FieldNotify, Setter, Getter)
	FString PlayerName;
	
	UPROPERTY()
	FString LoadSlotName;
	
	UPROPERTY()
	int32 SlotIndex;
	
	UPROPERTY()
	TEnumAsByte<ESaveSlotStatus> SlotStatus;
	
public: // FieldNotify Setter, Getter
	void SetPlayerName(FString InPlayerName) { UE_MVVM_SET_PROPERTY_VALUE_INLINE(PlayerName, InPlayerName); }
	FString GetPlayerName() const {	return PlayerName; }
	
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
};
