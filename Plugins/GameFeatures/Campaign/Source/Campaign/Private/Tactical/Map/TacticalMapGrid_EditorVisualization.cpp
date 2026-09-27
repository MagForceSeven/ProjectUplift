// Copyright Russell Aasland. All Rights Reserved.

#include "Tactical/Map/TacticalMapGrid_EditorVisualization.h"

#include "Tactical/Map/TacticalExtents.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(TacticalMapGrid_EditorVisualization)

#define LOCTEXT_NAMESPACE "TacticalMapGrid"

static TCustomShowFlag<> ShowTacticalGrid( TEXT("TacticalGrid"), true /*DefaultEnabled*/, SFG_Developer, LOCTEXT("ShowTacticalGrid", "Tactical Map Grid") );

class FTacticalMapGridProxy final : public FDebugRenderSceneProxy
{
public:
	explicit FTacticalMapGridProxy( const UPrimitiveComponent *InComponent ) : FDebugRenderSceneProxy( InComponent )
	{
		Component = InComponent;

		DrawType = EDrawType::WireMesh;
		DrawAlpha = 1.0f;

		ViewFlagIndex = uint32(FEngineShowFlags::FindIndexByName( TEXT("TacticalGrid") ) );
	}

	void Draw( )
	{
		static auto LineColor = FLinearColor::White.ToFColor( true );
		static auto Thickness = 1.0f;

		const auto TacticalExtents = CastChecked< ATacticalExtents >( Component->GetOwner( ) );
		const auto Location = TacticalExtents->GetActorLocation( );
		const auto Extents_Tile = TacticalExtents->GetExtents_Tile( );
		const auto Extents_World = TacticalExtents->GetExtents_World( );
		const auto HalfExtents_World = Extents_World * FVector( .5f, .5f, .0f );

		{
			auto XStart = Location - HalfExtents_World;
			const auto YExtent = FVector( .0f, Extents_World.Y, .0f );
			for (int x = 0; x <= Extents_Tile.X; x++)
			{
				Lines.Emplace( XStart, XStart + YExtent, LineColor, Thickness, ESceneDepthPriorityGroup::SDPG_Foreground );
			
				XStart.X += ATacticalExtents::TileWidth;
			}
		}

		{
			auto YStart = Location - HalfExtents_World;
			const auto XExtent = FVector( Extents_World.X, .0f, .0f );
			for (int y = 0; y <= Extents_Tile.Y; y++)
			{
				Lines.Emplace( YStart, YStart + XExtent, LineColor, Thickness, ESceneDepthPriorityGroup::SDPG_Foreground );

				YStart.Y += ATacticalExtents::TileWidth;
			}
		}
	}

	// Primitive Scene Proxy API
	FPrimitiveViewRelevance GetViewRelevance( const FSceneView* View ) const override
	{		
		FPrimitiveViewRelevance ViewRelevance;

		ViewRelevance.bDrawRelevance = IsShown( View ) && (ViewFlagIndex != INDEX_NONE) && View->Family->EngineShowFlags.GetSingleFlag( ViewFlagIndex );
		// We need to enable translucency for if we use DrawType SolidMesh
		ViewRelevance.bSeparateTranslucency = ViewRelevance.bNormalTranslucency = IsShown( View );
		ViewRelevance.bDynamicRelevance = true;
		ViewRelevance.bShadowRelevance = IsShadowCast( View );

		return ViewRelevance;	
	}

private:
	const UPrimitiveComponent *Component = nullptr;
};

UTacticalMapGrid_EditorVisualization::UTacticalMapGrid_EditorVisualization( )
{
	PrimaryComponentTick.bCanEverTick = false;
	PrimaryComponentTick.bStartWithTickEnabled = false;

	SetCastShadow(false);
	SetHiddenInGame(true);
	bVisibleInReflectionCaptures = false;
	bVisibleInRayTracing = false;
	bVisibleInRealTimeSkyCaptures = false;

	// Exclude this component from non-editor builds
	bIsEditorOnly = true;

#if WITH_EDITOR
	SetIsVisualizationComponent( true );
#endif
}

FDebugRenderSceneProxy* UTacticalMapGrid_EditorVisualization::CreateDebugSceneProxy( )
{
	const auto Ret = new FTacticalMapGridProxy( this );
	Ret->Draw( );
 
	return Ret;
}

FBoxSphereBounds UTacticalMapGrid_EditorVisualization::CalcBounds( const FTransform &LocalToWorld ) const
{
	FBoxSphereBounds::Builder BoundsBuilder;
	BoundsBuilder += Super::CalcBounds( LocalToWorld );

	const auto TacticalExtents = CastChecked< ATacticalExtents >( GetOwner( ) );
	const auto Location = TacticalExtents->GetActorLocation( );

	const auto HalfExtents = TacticalExtents->GetExtents_World( ) * FVector( .5f, .5f, .0f );

	const auto Height = TacticalExtents->GetExtentsHeight( );
	const auto HeightVector = FVector( .0f, .0f, Height / 2.f );

	const TArray< FVector > Corners =
	{
		Location + HeightVector + (HalfExtents * FVector( +1.f, +1.f, .0f )),
		Location + HeightVector + (HalfExtents * FVector( +1.f, -1.f, .0f )),
		Location + HeightVector + (HalfExtents * FVector( -1.f, +1.f, .0f )),
		Location + HeightVector + (HalfExtents * FVector( -1.f, -1.f, .0f )),

		Location - HeightVector + (HalfExtents * FVector( +1.f, +1.f, .0f )),
		Location - HeightVector + (HalfExtents * FVector( +1.f, -1.f, .0f )),
		Location - HeightVector + (HalfExtents * FVector( -1.f, +1.f, .0f )),
		Location - HeightVector + (HalfExtents * FVector( -1.f, -1.f, .0f )),
	};
	
	for (const auto &C : Corners)
		BoundsBuilder += C;

	return BoundsBuilder;
}

#undef LOCTEXT_NAMESPACE