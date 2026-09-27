// Copyright Russell Aasland. All Rights Reserved.

#include "Tactical/TacticalHUDWidget.h"

#include "DataStoreActors/BattleData.h"
#include "Tactical/TacticalTurnRuleset.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(TacticalHUDWidget)

void UTacticalHUDWidget::TransitionToStrategy( )
{
	ADS_BattleData::EndMission( this, true );

	const auto Ruleset = ATacticalTurnRuleset::GetSingleton( this );
	check( Ruleset != nullptr );

	Ruleset->EndCurrentTurn( );
}