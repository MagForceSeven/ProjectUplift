// Copyright Russell Aasland. All Rights Reserved.

#include "GameWorld/CampaignGameState.h"

#include "SaveGames/UpliftCampaignSaveUtilities.h"
#include "SaveGames/Blockers/ActiveVisBlocker.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(CampaignGameState)

void ACampaignGameState::BeginPlay( )
{
	Super::BeginPlay( );

	UUpliftCampaignSaveUtilities::AddSaveGameBlocker( this, FActiveVisBlocker( ) );
}
