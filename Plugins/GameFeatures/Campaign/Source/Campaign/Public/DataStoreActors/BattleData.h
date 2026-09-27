// Copyright Russell Aasland. All Rights Reserved.

#pragma once

#include "DataStoreSingleton.h"
#include "Framework/GameModeAssetProvider.h"
#include "Templates/ActorSingletonAccessor.h"

#include "BattleData.generated.h"

class ADS_Hero;

// Enumeration of the ways that a tactical map could be started
UENUM( )
enum class ETacticalMode : uint8
{
	// Regular gameplay
	Campaign,
	// Tactical match started from the Main Menu
	Simulator,
	// Tactical match started as a PlayInEditor tactical map
	PIE,
};

// The configuration of the battle
UCLASS( Blueprintable )
class CAMPAIGN_API ADS_BattleData : public ADataStoreSingleton, public IGameModeAssetProvider, public TActorSingletonAccessors< ADS_BattleData >
{
	GENERATED_BODY( )
public:
	// How this battle was started
	UPROPERTY( BlueprintReadOnly )
	ETacticalMode TacticalMode = ETacticalMode::Campaign;

	// The heroes that have been sent to this battle
	UPROPERTY( BlueprintReadOnly )
	TArray< TObjectPtr< ADS_Hero > > Squad;

	// Whether or not the battle is currently completed or not
	UPROPERTY( BlueprintReadOnly )
	bool bMissionComplete = false;

	// Whether or not the player won the battle
	UPROPERTY( BlueprintReadOnly )
	bool bPlayerVictory = false;
	
	// Mark the current mission has having been completed
	UFUNCTION( BlueprintCallable, Category = "Tactical Scripting|Battle Data", meta = (WorldContext = "WorldContext") )
	static void EndMission( const UObject *WorldContext, bool PlayerVictory = true );

	// Game Mode Asset Provider
	TSet< FPrimaryAssetId > GatherAssetsForModeBundles_Implementation( const FGameplayTag &Mode ) const override;
};