// Copyright Russell Aasland. All Rights Reserved.

#pragma once

#include "GameFramework/Volume.h"
#include "Templates/ActorSingletonAccessor.h"

#include "TacticalExtents.generated.h"

class UTacticalMapGrid_EditorVisualization;

// Custom type for integer-based grid coordinates
USTRUCT( BlueprintType ) 
struct FMapGridPos : public FIntVector
{
	GENERATED_BODY( )
public:
	// Constructors
	[[nodiscard]] FMapGridPos( ) = default;
	[[nodiscard]] FMapGridPos( int32 InX, int32 InY, int32 InZ ) : FIntVector( InX, InY, InZ ) { }
	[[nodiscard]] explicit FMapGridPos( const FIntVector &V ) : FIntVector( V ) { }
	[[nodiscard]] explicit FMapGridPos( EForceInit E ) : FIntVector( E ) { }
};

// Volume that defines the playable space of the level and the orientation of the grid
UCLASS( Placeable, HideCategories = (HLOD, Collision, Cooking, Replication, Networking, Mobile, RayTracing, BrushSettings) )
class CAMPAIGN_API ATacticalExtents : public AVolume, public TActorSingletonAccessors< ATacticalExtents >
{
	GENERATED_BODY( )
public:
	// The size of a single tactical tile
	static constexpr int TileWidth = 100;

	ATacticalExtents( );

	// Accessor to the size, in tiles, of the XY-plane of the playspace
	[[nodiscard]] FIntVector2 GetExtents_Tile( void ) const { return TileExtents; }
	
	// Accessor to the size, in world-space, of the playspace
	[[nodiscard]] FVector GetExtents_World( void ) const { return FVector( TileExtents.X, TileExtents.Y, 0.0f ) * TileWidth + FVector( 0.0f, 0.0f, ExtentsHeight ); }

	// Accessor to the height of the playspace
	[[nodiscard]] float GetExtentsHeight( void ) const { return ExtentsHeight; }

	// Actor API
	void OnConstruction(const FTransform &Transform) override;

	// Snap a world position to the map grid cell enclosing the world position
	UFUNCTION( BlueprintCallable, Category = "Tactical Map Extents" )
	[[nodiscard]] FMapGridPos SnapWorldToGrid( const FVector &WorldPosition ) const;

	// Convert a map grid cell into a world position (xy - centered, z - bottom)
	UFUNCTION( BlueprintCallable, Category = "Tactical Map Extents" )
	[[nodiscard]] FVector ConvertGridToWorld( const FMapGridPos &GridPos ) const;

	// Snap a world position to the map grid cell enclosing the world position
	UFUNCTION( BlueprintCallable, Category = "Tactical Map Extents", meta = (WorldContext = "WorldContext") )
	[[nodiscard]] static FMapGridPos SnapWorldPosToGridPos( const UObject *WorldContext, const FVector &WorldPosition );

	// Convert a map grid cell into a world position (xy - centered, z - bottom)
	UFUNCTION( BlueprintCallable, Category = "Tactical Map Extents", meta = (WorldContext = "WorldContext") )
	[[nodiscard]] static FVector ConvertGridPosToWorldPos( const UObject *WorldContext, const FMapGridPos &GridPos );

	// Object API
#if WITH_EDITOR
	[[nodiscard]] EDataValidationResult IsDataValid( FDataValidationContext &Context ) const override;
#endif

protected:
	// The number of tiles in each direction of the playspace
	UPROPERTY( EditAnywhere, BlueprintReadOnly, Category = "Tactical Extents" )
	FIntVector2 TileExtents;

	// The height of the play space
	UPROPERTY( EditAnywhere, BlueprintReadOnly, Category = "Tactical Extents", meta = (UIMin = 1.0f) )
	float ExtentsHeight;

#if WITH_EDITORONLY_DATA
	// Editor rendering of the tactical grid
	UPROPERTY( VisibleAnywhere )
	TObjectPtr< UTacticalMapGrid_EditorVisualization > VisualizationComponent;
#endif
};