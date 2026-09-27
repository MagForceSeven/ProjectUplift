// Copyright Russell Aasland. All Rights Reserved.

#pragma once

#include "Tactical/TacticalPlayerModeBase.h"
#include "Messenger/MessageTypes.h"

#include "Tactical/Map/TacticalExtents.h"

#include "PlayerMode_TacticalIdle.generated.h"

enum class ECursorMode : uint8;
class AMapGridCursor;

// Player mode for the idle state of tactical gameplay (waiting for player input)
UCLASS( )
class CAMPAIGN_API APlayerMode_TacticalIdle : public ATacticalPlayerModeBase
{
	GENERATED_BODY( )
public:
	APlayerMode_TacticalIdle( );

	// Actor API
	void Tick( float DeltaSeconds ) override;

protected:
	// Player Mode API
	void OnBeginMode_Implementation( ) override;
	void OnActivate_Implementation( APlayerModeBase *PreviousMode ) override;
	void OnPause_Implementation( APlayerModeBase *PreviousMode ) override;
	void OnResume_Implementation( APlayerModeBase *PreviousMode ) override;
	void OnDeactivate_Implementation( ) override;

private:
	// Change the overall mode of the grid cursor
	void SetCursorMode( ECursorMode NewMode );
	
	// Type to instance to highlight the cursor location
	UPROPERTY( EditDefaultsOnly )
	TSubclassOf< AMapGridCursor > GridCursorClass;

	// Instance of the class to highlight the cursor location
	UPROPERTY( )
	TObjectPtr< AMapGridCursor > GridCursor;

	// The current grid location of the cursor
	UPROPERTY( VisibleInstanceOnly )
	FMapGridPos CurrentGridPos;

	// Desired mode for the idle grid cursor
	UPROPERTY( VisibleInstanceOnly )
	ECursorMode CursorMode;
};

// Message indicating that the idle grid highlight of the cursor has changed to a new grid cell
USTRUCT( )
struct FMessage_GridCursorUpdate : public FSf_Message_Immediate
{
	GENERATED_BODY( )

	// The new grid location of the cursor
	UPROPERTY( BlueprintReadOnly )
	FMapGridPos CurrentGridPos;

	// The previous grid location of the cursor
	UPROPERTY( BlueprintReadOnly )
	FMapGridPos PreviousGridPos;
};