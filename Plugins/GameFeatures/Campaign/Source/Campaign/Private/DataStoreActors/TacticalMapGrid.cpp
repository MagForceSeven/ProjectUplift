// Copyright Russell Aasland. All Rights Reserved.

#include "DataStoreActors/TacticalMapGrid.h"

#include "Tactical/TacticalScopeAutoMembership.h"

#include "Tactical/Map/TacticalExtents.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(TacticalMapGrid)

ADS_TacticalMapGrid::ADS_TacticalMapGrid( )
{
	AddOwnedComponent( CreateDefaultSubobject< UTacticalScopeAutoMembership >( "TacticalScope" ) );
}

void ADS_TacticalMapGrid::OnCreate( )
{
	TacticalExtents = ATacticalExtents::GetSingleton( this );
	ensureAlways( TacticalExtents != nullptr );

	TempDrawGrid( );

	HandleOnCreate( );
}

void ADS_TacticalMapGrid::OnPostDeserialize_Implementation( )
{
	Super::OnPostDeserialize_Implementation( );

	TacticalExtents = ATacticalExtents::GetSingleton( this );
	ensureAlways( TacticalExtents != nullptr );

	TempDrawGrid( );

	// TODO: Verify/fixup local data against the Tactical Extents instance that was found
}

void ADS_TacticalMapGrid::TempDrawGrid( ) const
{
	if (TacticalExtents == nullptr)
		return;

	static auto LineColor = FLinearColor::White.ToFColor( true );
	static auto Thickness = 1.0f;

	const auto World = GetWorld( );

	const auto Location = TacticalExtents->GetActorLocation( );
	const auto Extents_Tile = TacticalExtents->GetExtents_Tile( );
	const auto Extents_World = TacticalExtents->GetExtents_World( );
	const auto HalfExtents_World = Extents_World * FVector( .5f, .5f, .0f );

	{
		auto XStart = Location - HalfExtents_World;
		const auto YExtent = FVector( .0f, Extents_World.Y, .0f );
		for (int x = 0; x <= Extents_Tile.X; x++)
		{
			DrawDebugLine( World, XStart, XStart + YExtent, LineColor, true, -1, ESceneDepthPriorityGroup::SDPG_Foreground, Thickness );
		
			XStart.X += ATacticalExtents::TileWidth;
		}
	}

	{
		auto YStart = Location - HalfExtents_World;
		const auto XExtent = FVector( Extents_World.X, .0f, .0f );
		for (int y = 0; y <= Extents_Tile.Y; y++)
		{
			DrawDebugLine( World, YStart, YStart + XExtent, LineColor, true, -1, ESceneDepthPriorityGroup::SDPG_Foreground, Thickness );

			YStart.Y += ATacticalExtents::TileWidth;
		}
	}
}
