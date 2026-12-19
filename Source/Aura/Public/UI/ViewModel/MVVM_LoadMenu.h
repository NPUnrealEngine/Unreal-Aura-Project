// NP Game Developer

#pragma once

#include "CoreMinimal.h"
#include "MVVMViewModelBase.h"
#include "MVVM_LoadMenu.generated.h"

/**
 * 
 */
UCLASS()
class AURA_API UMVVM_LoadMenu : public UMVVMViewModelBase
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
};
