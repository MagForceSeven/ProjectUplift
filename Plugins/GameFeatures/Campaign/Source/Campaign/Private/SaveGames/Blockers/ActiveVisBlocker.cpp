
#include "SaveGames/Blockers/ActiveVisBlocker.h"

#include "ActionVis/VisManager.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(ActiveVisBlocker)

bool FActiveVisBlocker::IsSavingBlocked( const UObject *WorldContext, FString &OutReason ) const
{
	const auto VisManager = UVisManager::GetSubsystem( WorldContext );
	
	if (VisManager == nullptr)
		return false; // no Manager to be busy, I guess that's safe

	if (VisManager->IsBusy( ))
	{
		OutReason = TEXT( "A Visualization is Active." );
		return true;
	}

	return false;
}
