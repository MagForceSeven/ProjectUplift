// Copyright Russell Aasland. All Rights Reserved.

#pragma once

#include "LevelMetadata.h"

#include "TacticalMapDefinition.generated.h"

// Metadata about tactical map locations
UCLASS( )
class CAMPAIGN_API UTacticalMapDefinition : public ULevelMetadata
{
	GENERATED_BODY( )
public:
	// The size of the tactical extents volume in the level
	UPROPERTY( VisibleAnywhere, BlueprintReadOnly )
	FIntVector2 MapSize;

	// Errors that were present when metadata was exported from the level
	UPROPERTY( VisibleAnywhere )
	TArray< FString > MapErrors;

	// Verifiable Asset API
	void Verify( const UObject *WorldContext ) override;

protected:
#if WITH_EDITOR
	// Level Metadata API
	[[nodiscard]] bool ShouldCreateMetadata( const UWorld *World ) const override;
	void InitializeMetadata( const UWorld *World ) override;
#endif
};