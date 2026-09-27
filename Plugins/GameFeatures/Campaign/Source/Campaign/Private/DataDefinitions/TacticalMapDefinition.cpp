// Copyright Russell Aasland. All Rights Reserved.

#include "DataDefinitions/TacticalMapDefinition.h"

#include "GameWorld/UpliftWorldSettings.h"
#include "Tactical/Map/TacticalExtents.h"
#include "Tactical/TacticalGameMode.h"

#include "AssetValidation/AssetChecks.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(TacticalMapDefinition)

void UTacticalMapDefinition::Verify( const UObject *WorldContext )
{
	Super::Verify( WorldContext );

	for (const auto &Error : MapErrors)
		AssetChecks::AC_Message( this, Error, WorldContext );
}

#if WITH_EDITOR
bool UTacticalMapDefinition::ShouldCreateMetadata( const UWorld *World ) const
{
	if (!IsValid( World ))
		return false;

	const auto WorldSettings = CastChecked< AUpliftWorldSettings >( World->GetWorldSettings( ) );

	return WorldSettings->GetWorldType( ).MatchesTag( ATacticalGameMode::WorldType_Tactical );
}

void UTacticalMapDefinition::InitializeMetadata( const UWorld *World )
{
	Super::InitializeMetadata( World );

	const auto Extents = ATacticalExtents::GetSingleton( World );
	if (Extents != nullptr)
	{
		MapSize = Extents->GetExtents_Tile( );
	}
	else
	{
		MapErrors.Push( TEXT( "No Tactical Extents Volume present" ) );
	}
}
#endif