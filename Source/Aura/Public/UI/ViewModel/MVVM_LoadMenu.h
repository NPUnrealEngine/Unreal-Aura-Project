// NP Game Developer

#pragma once

#include "CoreMinimal.h"
#include "MVVMViewModelBase.h"
#include "MVVM_LoadMenu.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FSlotSelected);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnSlotDeleted);

class UMVVM_LoadSlot;
/**
 * 
 */
UCLASS()
class AURA_API UMVVM_LoadMenu : public UMVVMViewModelBase
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UMVVM_LoadSlot> LoadSlotViewModelClass;
	
	/**
	 * This is used for init viewmodel only, should be removed later
	 * 
	 * Bind this to any widget's opacity property so viewmodel will be created when
	 * using PropertyPath for ViewModel's CreationType
	 */
	UPROPERTY(BlueprintReadWrite, FieldNotify)
	float Opacity = 1.0f;

public: // Delegate
	/**
	 * Delegate is called when a save slot is selected 
	 */
	UPROPERTY(BlueprintAssignable)
	FSlotSelected SlotSelectedDelegate;

	/**
	 * Delegate is called when a slot is deleted
	 */
	UPROPERTY(BlueprintAssignable)
	FOnSlotDeleted OnSlotDeletedDelegate;
	
public:
	void InitializeLoadSlots();
	
	UFUNCTION(BlueprintPure)
	UMVVM_LoadSlot* GetLoadSlotViewModelByIndex(const int32 Index);
	
	UFUNCTION(BlueprintCallable)
	void NewSlotButtonPressed(int32 SlotIndex, const FString& EnteredName);
	
	UFUNCTION(BlueprintCallable)
	void NewGameButtonPressed(int32 SlotIndex);
	
	UFUNCTION(BlueprintCallable)
	void SelectSlotButtonPressed(int32 SlotIndex);
	
	UFUNCTION(BlueprintCallable)
	void DeleteButtonPressed();
	
	UFUNCTION(BlueprintCallable)
	void PlayButtonPressed();

	/**
	 * Load for each slots
	 */
	void LoadData();
	
private:
	UPROPERTY()
	TMap<int32, UMVVM_LoadSlot*> LoadSlots;
	
	UPROPERTY()
	TObjectPtr<UMVVM_LoadSlot> LoadSlot_0;
	
	UPROPERTY()
	TObjectPtr<UMVVM_LoadSlot> LoadSlot_1;
	
	UPROPERTY()
	TObjectPtr<UMVVM_LoadSlot> LoadSlot_2;
	
	UPROPERTY()
	TWeakObjectPtr<UMVVM_LoadSlot> SelectedSlot;
};
