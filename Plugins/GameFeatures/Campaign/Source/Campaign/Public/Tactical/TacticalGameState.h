// Copyright Russell Aasland. All Rights Reserved.

#pragma once

#include "GameWorld/CampaignGameState.h"

#include "TacticalGameState.generated.h"

// Base type for game states to be associated with TacticalGameMode
UCLASS( )
class CAMPAIGN_API ATacticalGameState : public ACampaignGameState
{
	GENERATED_BODY( )
public:
	// Game Mode Base API
	void ReceivedGameModeClass( void ) override;

protected:
	// Actor API
	void BeginPlay( ) override;
};