
#include "SaveGames/Blockers/TacticalRulesetBlocker.h"

#include "Tactical/TacticalTurnRuleset.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(TacticalRulesetBlocker)

bool FTacticalRulesetBlocker::IsSavingBlocked( const UObject *WorldContext, FString &OutReason ) const
{
	const auto Ruleset = ATacticalTurnRuleset::GetSingleton( WorldContext );
	
	if (Ruleset == nullptr)
	{
		OutReason = TEXT( "No Tactical Ruleset available yet." );
		return true;
	}

	if (Ruleset->GetCurrentState( ) != ATacticalTurnRuleset::StateName_Action)
	{
		OutReason = TEXT( "Tactical Ruleset not in a state that allows saving." );
		return true;
	}
	
	return false;
}
