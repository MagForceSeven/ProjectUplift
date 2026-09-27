// Copyright Russell Aasland. All Rights Reserved.

#include "Tactical/PlayerModes/PlayerMode_TacticalIdle.h"

#include "Tactical/PlayerModes/TacticalIdlePawn.h"
#include "Tactical/Map/MapGridCursor.h"
#include "Tactical/Map/TacticalExtents.h"

// Engine
#include "Kismet/GameplayStatics.h"
#include "Messenger/Messenger.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(PlayerMode_TacticalIdle)

APlayerMode_TacticalIdle::APlayerMode_TacticalIdle( )
{
	PawnClass = ATacticalIdlePawn::StaticClass( );

	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = true;

	CurrentGridPos = FMapGridPos( -1, -1, -1 );
}

void APlayerMode_TacticalIdle::OnBeginMode_Implementation( )
{
	// create an instance of the highlight cursor and tint it the appropriate selection color
	if (ensureMsgf( GridCursorClass != nullptr, TEXT( "ATacticalIdlePawn::GridCursorClass not configured in type %s" ), *GetClass( )->GetFName( ).ToString( ) ))
	{
		GridCursor = GetWorld( )->SpawnActor< AMapGridCursor >( GridCursorClass );

		if (!ensureMsgf( GridCursor != nullptr, TEXT( "ATacticalIdlePawn failed to construct grid cursor" ) ))
			CursorMode = ECursorMode::Error;
	}
	else
	{
		SetActorTickEnabled( false );
		CursorMode = ECursorMode::Error;
	}

	SetCursorMode( ECursorMode::Hidden );
}

void APlayerMode_TacticalIdle::OnActivate_Implementation( APlayerModeBase *PreviousMode )
{
	SetCursorMode( ECursorMode::Invalid );
}

void APlayerMode_TacticalIdle::OnPause_Implementation( APlayerModeBase *PreviousMode )
{
	SetCursorMode( ECursorMode::Hidden );
}

void APlayerMode_TacticalIdle::OnResume_Implementation( APlayerModeBase *PreviousMode )
{
	SetCursorMode( ECursorMode::Invalid );
}

void APlayerMode_TacticalIdle::OnDeactivate_Implementation( )
{
	if (GridCursor != nullptr)
		GridCursor->Destroy( );
	GridCursor = nullptr;
}

void APlayerMode_TacticalIdle::Tick( float DeltaSeconds )
{
	Super::Tick( DeltaSeconds );

	const auto PlayerController = GetPlayerController( );

	const bool bUpdateCursor = (CursorMode != ECursorMode::Hidden) && (CursorMode != ECursorMode::Error);
	if ((GridCursor != nullptr) && (PlayerController != nullptr) && bUpdateCursor)
	{
		const auto LocalPlayer = Cast< ULocalPlayer >( PlayerController->Player );
		const auto Extents = ATacticalExtents::GetSingleton( this );
		check( Extents != nullptr );

		const FPlane MapPlane( Extents->GetActorLocation( ), FVector::UpVector );
		if ((LocalPlayer == nullptr) || (LocalPlayer->ViewportClient == nullptr))
			return;

		FVector2D MousePosition;
		if (!LocalPlayer->ViewportClient->GetMousePosition( MousePosition ))
			return;

		FVector WorldOrigin;
		FVector WorldDirection;
		if (!UGameplayStatics::DeprojectScreenToWorld( PlayerController, MousePosition, WorldOrigin, WorldDirection ))
			return;

		const auto TraceResult = FMath::RayPlaneIntersection( WorldOrigin, WorldDirection, MapPlane );

		const auto TraceGridPos = Extents->SnapWorldToGrid( TraceResult );
		if (TraceGridPos != CurrentGridPos)
		{
			const auto PreviousGridPos = CurrentGridPos;
			CurrentGridPos = TraceGridPos;
			const auto TileWorldPos = Extents->ConvertGridToWorld( TraceGridPos );

			GridCursor->SetActorLocation( TileWorldPos );

			UStarfireMessenger::GetSubsystem( this )->Broadcast< FMessage_GridCursorUpdate >( { .CurrentGridPos = CurrentGridPos, .PreviousGridPos = PreviousGridPos } );
		}
	}
}

void APlayerMode_TacticalIdle::SetCursorMode( ECursorMode NewMode )
{
	if (CursorMode == ECursorMode::Error)
		return; // no cursor updates allowed
	if ((CursorMode == ECursorMode::Hidden) && (NewMode != ECursorMode::Invalid))
		return; // resetting from hidden

	CursorMode = NewMode;

	if (CursorMode == ECursorMode::Invalid)
		GridCursor->SetCursorMode( ECursorMode::Visible );
	else
		GridCursor->SetCursorMode( CursorMode );
}