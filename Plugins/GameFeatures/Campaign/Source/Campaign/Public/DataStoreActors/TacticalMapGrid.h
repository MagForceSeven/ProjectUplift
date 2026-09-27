// Copyright Russell Aasland. All Rights Reserved.

#pragma once

#include "DataStoreSingleton.h"
#include "Templates/ActorSingletonAccessor.h"

#include "TacticalMapGrid.generated.h"

class ATacticalExtents;

// Data Store actor that tracks runtime data about the map grid
UCLASS( )
class CAMPAIGN_API ADS_TacticalMapGrid : public ADataStoreSingleton, public TActorSingletonAccessors< ADS_TacticalMapGrid >
{
	GENERATED_BODY( )
public:
	ADS_TacticalMapGrid( );

	// One-time initialization trigger
	void OnCreate( void );

protected:
	// Hook for derived types to respond to the initial creation of this singleton
	UFUNCTION( BlueprintNativeEvent, BlueprintCallable )
	void HandleOnCreate( );
	virtual void HandleOnCreate_Implementation( ) { }

	// Data Store Actor API
	void OnPostDeserialize_Implementation( ) override;

	// The associated extents for the active tactical map (excluded from save-games)
	UPROPERTY( BlueprintReadOnly, Transient )
	TObjectPtr< ATacticalExtents > TacticalExtents;

	// Utility to setup the temporary method of drawing the map grid over the map terrain
	void TempDrawGrid( void ) const;
};