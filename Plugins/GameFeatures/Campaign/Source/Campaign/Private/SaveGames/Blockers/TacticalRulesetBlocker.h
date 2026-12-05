
#pragma once

#include "SaveData/SaveBlockerBase.h"

#include "TacticalRulesetBlocker.generated.h"

// Save game blocker which prevents saving based on the state of the TacticalTurnRuleset
USTRUCT( )
struct FTacticalRulesetBlocker : public FSaveBlockerBase
{
	GENERATED_BODY( )
protected:
	// Save Blocker Base
	bool IsSavingBlocked( const UObject *WorldContext, FString &OutReason ) const override;
};