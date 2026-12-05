// Copyright Russell Aasland. All Rights Reserved.

#include "Tactical/TacticalGameState.h"

#include "Tactical/TacticalGameMode.h"
#include "Tactical/TacticalTurnRuleset.h"

#include "SaveGames/UpliftCampaignSaveUtilities.h"
#include "SaveGames/Blockers/TacticalRulesetBlocker.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(TacticalGameState)

void ATacticalGameState::BeginPlay( )
{
	Super::BeginPlay( );

	UUpliftCampaignSaveUtilities::AddSaveGameBlocker( this, FTacticalRulesetBlocker( ) );
}

void ATacticalGameState::ReceivedGameModeClass( void )
{
	Super::ReceivedGameModeClass( );

	const auto TacticalMode = Cast< ATacticalGameMode >( GetDefaultGameMode( ) );
	check( TacticalMode != nullptr );

	const auto MyWorld = GetWorld( );
	if ((MyWorld->WorldType != EWorldType::Game) && (MyWorld->WorldType != EWorldType::PIE))
		return; // Any other type we don't need to be spawning these Actors

	if (ensureAlways( TacticalMode->TurnRulesType != nullptr ))
		MyWorld->SpawnActor< ATacticalTurnRuleset >( TacticalMode->TurnRulesType.Get( ) );
}