// Copyright Russell Aasland. All Rights Reserved.

#pragma once

#include "GameWorld/UpliftGameState.h"

#include "CampaignGameState.generated.h"

// Base type for game states to be associated with CampaignGameMode
UCLASS( )
class CAMPAIGN_API ACampaignGameState : public AUpliftGameState
{
	GENERATED_BODY( )
public:
	
protected:
	// Actor API
	void BeginPlay( ) override;
};