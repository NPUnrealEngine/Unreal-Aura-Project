// NP Game Developer


#include "UI/ViewModel/MVVM_LoadSlot.h"

void UMVVM_LoadSlot::InitializeSlot()
{
	//TODO: Check slot status base on loaded data
	SetWidgetSwitcherIndexDelegate.Broadcast(2);
}
