
#pragma once

#include "SaveData/SaveBlockerBase.h"

#include "ActiveVisBlocker.generated.h"

// A save game blocker that checks the state of the VisManager (busty = no saving)
USTRUCT( )
struct FActiveVisBlocker : public FSaveBlockerBase
{
	GENERATED_BODY( )
protected:
	// Save Blocker Base
	bool IsSavingBlocked( const UObject *WorldContext, FString &OutReason ) const override;
};