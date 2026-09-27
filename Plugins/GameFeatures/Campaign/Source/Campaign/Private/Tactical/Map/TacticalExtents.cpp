// Copyright Russell Aasland. All Rights Reserved.

#include "Tactical/Map/TacticalExtents.h"

#include "GameWorld/UpliftWorldSettings.h"
#include "Tactical/TacticalGameMode.h"

// Engine
#include "Components/BrushComponent.h"
#include "Misc/DataValidation.h"

#if WITH_EDITOR
	#include "Tactical/Map/TacticalMapGrid_EditorVisualization.h"

	#include "Builders/CubeBuilder.h"
#endif

#include UE_INLINE_GENERATED_CPP_BY_NAME(TacticalExtents)

ATacticalExtents::ATacticalExtents( )
{
	PrimaryActorTick.bCanEverTick = false;
	PrimaryActorTick.bStartWithTickEnabled = false;

	RootComponent = CreateDefaultSubobject< USceneComponent >( "RootComponent" );

#if WITH_EDITOR
	VisualizationComponent = CreateEditorOnlyDefaultSubobject< UTacticalMapGrid_EditorVisualization >( "MapGrid" );
	VisualizationComponent->SetupAttachment( RootComponent );
#endif

	TileExtents = { 10, 10 };
	ExtentsHeight = 100.0f;

	const auto ExtentsBrush = GetBrushComponent( );
	ExtentsBrush->SetGenerateOverlapEvents( false );
	ExtentsBrush->CanCharacterStepUpOn = ECanBeCharacterBase::ECB_No;
	ExtentsBrush->SetCollisionEnabled( ECollisionEnabled::NoCollision );
	ExtentsBrush->SetCollisionProfileName( UCollisionProfile::NoCollision_ProfileName );
	UpdateOverlapsMethodDuringLevelStreaming = EActorUpdateOverlapsMethod::NeverUpdate;
}

void ATacticalExtents::OnConstruction( const FTransform &Transform )
{
	Super::OnConstruction( Transform );

#if WITH_EDITOR
	if (const auto CubeBuilder = Cast< UCubeBuilder >( BrushBuilder.Get( ) ))
	{
		const auto HeightDiff = ExtentsHeight - CubeBuilder->Z;

		CubeBuilder->X = TileExtents.X * TileWidth;
		CubeBuilder->Y = TileExtents.Y * TileWidth;
		CubeBuilder->Z = ExtentsHeight;

		const auto Location = GetActorLocation( );
		// TODO: This doesn't interact well with the Location-snapping settings
		SetActorLocation( Location + FVector( 0, 0, HeightDiff / 2.0f ) );

		CubeBuilder->Build( GetWorld( ), this );
	}
	else
	{
		ensureMsgf( BrushBuilder == nullptr, TEXT( "Tactical Extents Brush Builder an unexpected type!" ) );
	}
#endif
}

FMapGridPos ATacticalExtents::SnapWorldToGrid( const FVector &WorldPosition ) const
{
	const auto GridMin = GetActorLocation( ) - (FVector( TileExtents.X, TileExtents.Y, 0.0f ) * (TileWidth / 2.0f));
	const auto GridLocal = WorldPosition - GridMin;
	const auto FloatGrid = GridLocal / (double)TileWidth;

	// TODO: Actually handle Z
	return FMapGridPos( FMath::TruncToInt32( FloatGrid.X ), FMath::TruncToInt32( FloatGrid.Y ), 0 );
}

FVector ATacticalExtents::ConvertGridToWorld( const FMapGridPos &GridPos ) const
{
	// TODO: Actually handle Z
	const auto GridMin = GetActorLocation( ) - (FVector( TileExtents.X, TileExtents.Y, 0.0f ) * (TileWidth / 2.0f));

	return GridMin + FVector( TileWidth * GridPos.X + TileWidth / 2.0f, TileWidth * GridPos.Y + TileWidth / 2.0f, GetActorLocation( ).Z );
}

FMapGridPos ATacticalExtents::SnapWorldPosToGridPos( const UObject *WorldContext, const FVector &WorldPosition )
{
	if (const auto Extents = GetSingleton( WorldContext ))
		return Extents->SnapWorldToGrid( WorldPosition );

	ensureAlwaysMsgf( false, TEXT( "SnapWorldPosToGridPos - failed to find Tactical Extents Actor." ) );
	return { };
}

FVector ATacticalExtents::ConvertGridPosToWorldPos( const UObject *WorldContext, const FMapGridPos &GridPos )
{
	if (const auto Extents = GetSingleton( WorldContext ))
		return Extents->ConvertGridToWorld( GridPos );

	ensureAlwaysMsgf( false, TEXT( "SnapWorldPosToGridPos - failed to find Tactical Extents Actor." ) );
	return { };
}

#if WITH_EDITOR
EDataValidationResult ATacticalExtents::IsDataValid( FDataValidationContext &Context ) const
{
	auto Result = Super::IsDataValid( Context );

	const auto WorldSettings = CastChecked< AUpliftWorldSettings >( GetWorld( )->GetWorldSettings( ) );

	if (!WorldSettings->GetWorldType( ).MatchesTag( ATacticalGameMode::WorldType_Tactical ))
	{
		Context.AddError( INVTEXT("Tactical Extents placed in a World not identified for Tactical Gameplay.") );
		Result = CombineDataValidationResults( Result, EDataValidationResult::Invalid );
	}

	return Result;
}
#endif