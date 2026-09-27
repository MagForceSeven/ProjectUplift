// Copyright Russell Aasland. All Rights Reserved.

#include "DataStoreActors/BattleData.h"

#include "DataStoreActors/Hero.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(BattleData)

void ADS_BattleData::EndMission( const UObject *WorldContext, bool PlayerVictory )
{
	const auto BattleData = GetSingleton( WorldContext );
	check( BattleData );
	
	BattleData->bMissionComplete = true;
	BattleData->bPlayerVictory = PlayerVictory;
}

TSet< FPrimaryAssetId > ADS_BattleData::GatherAssetsForModeBundles_Implementation( const FGameplayTag &Mode ) const
{
	TSet< FPrimaryAssetId > Results;

	for (const auto &Hero : Squad)
		IGameModeAssetProvider::Execute_GatherAssetsForModeBundles( Hero, Mode );

	return Results;
}
