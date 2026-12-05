// Copyright Russell Aasland. All Rights Reserved.

#include "Tactical/TacticalTurnRuleset.h"

#include "Tactical/TacticalTurnMessages.h"
#include "Tactical/TacticalRulesetVis.h"

#include "DataStoreActors/BattleData.h"
#include "GameWorld/CampaignGameMode.h"
#include "Settings/CampaignSettings.h"

#include "SaveGames/UpliftCampaignSaveSubsystem.h"
#include "SaveGames/UpliftCampaignSaveUtilities.h"

// Starfire Messenger
#include "Messenger/Messenger.h"

// Starfire Action Vis
#include "ActionVis/VisManager.h"

// Engine
#include "Kismet/GameplayStatics.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(TacticalTurnRuleset)

UE_DEFINE_GAMEPLAY_TAG( ATacticalTurnRuleset::StateName_CreateTactical,		"Ruleset.State.CreateTactical" )
UE_DEFINE_GAMEPLAY_TAG( ATacticalTurnRuleset::StateName_LoadTactical,		"Ruleset.State.LoadTactical" )
UE_DEFINE_GAMEPLAY_TAG( ATacticalTurnRuleset::StateName_BeginRound,			"Ruleset.State.BeginRound" )
UE_DEFINE_GAMEPLAY_TAG( ATacticalTurnRuleset::StateName_PreTurn,			"Ruleset.State.PreTurn" )
UE_DEFINE_GAMEPLAY_TAG( ATacticalTurnRuleset::StateName_BeginTurn,			"Ruleset.State.BeginTurn" )
UE_DEFINE_GAMEPLAY_TAG( ATacticalTurnRuleset::StateName_Action,				"Ruleset.State.Action" )
UE_DEFINE_GAMEPLAY_TAG( ATacticalTurnRuleset::StateName_StartVisualization,	"Ruleset.State.StartVisualization" )
UE_DEFINE_GAMEPLAY_TAG( ATacticalTurnRuleset::StateName_EndVisualization,	"Ruleset.State.EndVisualization" )
UE_DEFINE_GAMEPLAY_TAG( ATacticalTurnRuleset::StateName_EndTurn,			"Ruleset.State.EndTurn" )
UE_DEFINE_GAMEPLAY_TAG( ATacticalTurnRuleset::StateName_PreCombat,			"Ruleset.State.PreCombat" )
UE_DEFINE_GAMEPLAY_TAG( ATacticalTurnRuleset::StateName_BeginCombat,		"Ruleset.State.BeginCombat" )
UE_DEFINE_GAMEPLAY_TAG( ATacticalTurnRuleset::StateName_EndCombat,			"Ruleset.State.EndCombat" )
UE_DEFINE_GAMEPLAY_TAG( ATacticalTurnRuleset::StateName_EndRound,			"Ruleset.State.EndRound" )
UE_DEFINE_GAMEPLAY_TAG( ATacticalTurnRuleset::StateName_EndTactical,		"Ruleset.State.EndTactical" )

const FString ATacticalTurnRuleset::TacticalStartCheckpointName( "TacticalStart" );
const FString ATacticalTurnRuleset::TurnStartCheckpointName( "TurnStart" );

ATacticalTurnRuleset::ATacticalTurnRuleset( )
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = true;

	// when this isn't the class default object, we should build out the state machine
	if (!IsTemplate( ))
	{
		SetStateBeginDelegate( StateName_CreateTactical, FFSMStateChangeDelegate::CreateUObject( this, &ATacticalTurnRuleset::CreateTactical_Begin ) );
		SetStateBeginDelegate( StateName_LoadTactical, FFSMStateChangeDelegate::CreateUObject( this, &ATacticalTurnRuleset::LoadTactical_Begin ) );
		SetStateBeginDelegate( StateName_BeginRound, FFSMStateChangeDelegate::CreateUObject( this, &ATacticalTurnRuleset::BeginRound_Begin ) );
		SetStateBeginDelegate( StateName_PreTurn, FFSMStateChangeDelegate::CreateUObject( this, &ATacticalTurnRuleset::PreTurn_Begin ) );
		SetStateBeginDelegate( StateName_BeginTurn, FFSMStateChangeDelegate::CreateUObject( this, &ATacticalTurnRuleset::BeginTurn_Begin ) );
		SetStateBeginDelegate( StateName_Action, FFSMStateChangeDelegate::CreateUObject( this, &ATacticalTurnRuleset::Action_Begin ) );
		SetStateBeginDelegate( StateName_StartVisualization, FFSMStateChangeDelegate::CreateUObject( this, &ATacticalTurnRuleset::StartVisualization_Begin ) );
		SetStateBeginDelegate( StateName_EndVisualization, FFSMStateChangeDelegate::CreateUObject( this, &ATacticalTurnRuleset::EndVisualization_Begin ) );
		SetStateBeginDelegate( StateName_EndTurn, FFSMStateChangeDelegate::CreateUObject( this, &ATacticalTurnRuleset::EndTurn_Begin ) );
		SetStateBeginDelegate( StateName_PreCombat, FFSMStateChangeDelegate::CreateUObject( this, &ATacticalTurnRuleset::PreCombat_Begin ) );
		SetStateBeginDelegate( StateName_BeginCombat, FFSMStateChangeDelegate::CreateUObject( this, &ATacticalTurnRuleset::BeginCombat_Begin ) );
		SetStateBeginDelegate( StateName_EndCombat, FFSMStateChangeDelegate::CreateUObject( this, &ATacticalTurnRuleset::EndCombat_Begin ) );
		SetStateBeginDelegate( StateName_EndRound, FFSMStateChangeDelegate::CreateUObject( this, &ATacticalTurnRuleset::EndRound_Begin ) );
		SetStateBeginDelegate( StateName_EndTactical, FFSMStateChangeDelegate::CreateUObject( this, &ATacticalTurnRuleset::EndTactical_Begin ) );

		SetStateEndDelegate( StateName_CreateTactical, FFSMStateChangeDelegate::CreateUObject( this, &ATacticalTurnRuleset::CreateTactical_End ) );
		SetStateEndDelegate( StateName_LoadTactical, FFSMStateChangeDelegate::CreateUObject( this, &ATacticalTurnRuleset::LoadTactical_End ) );
		SetStateEndDelegate( StateName_BeginRound, FFSMStateChangeDelegate::CreateUObject( this, &ATacticalTurnRuleset::BeginRound_End ) );
		SetStateEndDelegate( StateName_PreTurn, FFSMStateChangeDelegate::CreateUObject( this, &ATacticalTurnRuleset::PreTurn_End ) );
		SetStateEndDelegate( StateName_BeginTurn, FFSMStateChangeDelegate::CreateUObject( this, &ATacticalTurnRuleset::BeginTurn_End ) );
		SetStateEndDelegate( StateName_Action, FFSMStateChangeDelegate::CreateUObject( this, &ATacticalTurnRuleset::Action_End ) );
		SetStateEndDelegate( StateName_StartVisualization, FFSMStateChangeDelegate::CreateUObject( this, &ATacticalTurnRuleset::StartVisualization_End ) );
		SetStateEndDelegate( StateName_EndVisualization, FFSMStateChangeDelegate::CreateUObject( this, &ATacticalTurnRuleset::EndVisualization_End ) );
		SetStateEndDelegate( StateName_EndTurn, FFSMStateChangeDelegate::CreateUObject( this, &ATacticalTurnRuleset::EndTurn_End ) );
		SetStateEndDelegate( StateName_PreCombat, FFSMStateChangeDelegate::CreateUObject( this, &ATacticalTurnRuleset::PreCombat_End ) );
		SetStateEndDelegate( StateName_BeginCombat, FFSMStateChangeDelegate::CreateUObject( this, &ATacticalTurnRuleset::BeginCombat_End ) );
		SetStateEndDelegate( StateName_EndCombat, FFSMStateChangeDelegate::CreateUObject( this, &ATacticalTurnRuleset::EndCombat_End ) );
		SetStateEndDelegate( StateName_EndRound, FFSMStateChangeDelegate::CreateUObject( this, &ATacticalTurnRuleset::EndRound_End ) );
		SetStateEndDelegate( StateName_EndTactical, FFSMStateChangeDelegate::CreateUObject( this, &ATacticalTurnRuleset::EndTactical_End ) );

		SetStateTickDelegate( StateName_CreateTactical, FFSMStateTickDelegate::CreateUObject( this, &ATacticalTurnRuleset::CreateTactical_Tick ) );
		SetStateTickDelegate( StateName_LoadTactical, FFSMStateTickDelegate::CreateUObject( this, &ATacticalTurnRuleset::LoadTactical_Tick ) );
		SetStateTickDelegate( StateName_BeginRound, FFSMStateTickDelegate::CreateUObject( this, &ATacticalTurnRuleset::BeginRound_Tick ) );
		SetStateTickDelegate( StateName_PreTurn, FFSMStateTickDelegate::CreateUObject( this, &ATacticalTurnRuleset::PreTurn_Tick ) );
		SetStateTickDelegate( StateName_BeginTurn, FFSMStateTickDelegate::CreateUObject( this, &ATacticalTurnRuleset::BeginTurn_Tick ) );
		SetStateTickDelegate( StateName_Action, FFSMStateTickDelegate::CreateUObject( this, &ATacticalTurnRuleset::Action_Tick ) );
		SetStateTickDelegate( StateName_StartVisualization, FFSMStateTickDelegate::CreateUObject( this, &ATacticalTurnRuleset::StartVisualization_Tick ) );
		SetStateTickDelegate( StateName_EndVisualization, FFSMStateTickDelegate::CreateUObject( this, &ATacticalTurnRuleset::EndVisualization_Tick ) );
		SetStateTickDelegate( StateName_EndTurn, FFSMStateTickDelegate::CreateUObject( this, &ATacticalTurnRuleset::EndTurn_Tick ) );
		SetStateTickDelegate( StateName_PreCombat, FFSMStateTickDelegate::CreateUObject( this, &ATacticalTurnRuleset::PreCombat_Tick ) );
		SetStateTickDelegate( StateName_BeginCombat, FFSMStateTickDelegate::CreateUObject( this, &ATacticalTurnRuleset::BeginCombat_Tick ) );
		SetStateTickDelegate( StateName_EndCombat, FFSMStateTickDelegate::CreateUObject( this, &ATacticalTurnRuleset::EndCombat_Tick ) );
		SetStateTickDelegate( StateName_EndRound, FFSMStateTickDelegate::CreateUObject( this, &ATacticalTurnRuleset::EndRound_Tick ) );
		SetStateTickDelegate( StateName_EndTactical, FFSMStateTickDelegate::CreateUObject( this, &ATacticalTurnRuleset::EndTactical_Tick ) );
	}
}

void ATacticalTurnRuleset::BeginPlay( )
{
	Super::BeginPlay( );

	Messenger = UStarfireMessenger::GetSubsystem( this );
	check( Messenger != nullptr );

	VisManager = UVisManager::GetSubsystem( this );
	check( VisManager != nullptr );

	if (PendingState.IsValid( ))
		GotoState( PendingState );
}

void ATacticalTurnRuleset::Tick( float DeltaTime )
{
	Super::Tick( DeltaTime );

	StateMachineTick( DeltaTime );
}

void ATacticalTurnRuleset::HandleNewTacticalSession( )
{
	if (HasActorBegunPlay( ))
		GotoState( StateName_CreateTactical );
	else
		PendingState = StateName_CreateTactical;
}

void ATacticalTurnRuleset::HandleLoadedTacticalSession( )
{
	if (HasActorBegunPlay( ))
		GotoState( StateName_LoadTactical );
	else
		PendingState = StateName_LoadTactical;
}

void ATacticalTurnRuleset::EndCurrentTurn( )
{
	if (!IsInState( StateName_Action ))
		return;

	GotoState( StateName_EndTurn );
}

void ATacticalTurnRuleset::EndCurrentTurn( const UObject *WorldContext )
{
	if (const auto TurnRuleset = GetSingleton( WorldContext ))
		TurnRuleset->EndCurrentTurn( );
}

//*********************************************************************
// Create Tactical
//*********************************************************************
void ATacticalTurnRuleset::CreateTactical_Begin( const FGameplayTag &PreviousState )
{
	MaybeQueueStateVisualization( );

	Messenger->Broadcast< FTacticalTurnMessage_CreateTactical >( );

	QueuedSaveCheckpoints.Add( TacticalStartCheckpointName );
}

void ATacticalTurnRuleset::CreateTactical_Tick( float DeltaT )
{
	if (!IsWaitingOnVisualization( ))
		GotoState( StateName_BeginRound );
}

void ATacticalTurnRuleset::CreateTactical_End( const FGameplayTag &NextState )
{
}

//*********************************************************************
// Load Tactical
//*********************************************************************
void ATacticalTurnRuleset::LoadTactical_Begin( const FGameplayTag &PreviousState )
{
	MaybeQueueStateVisualization( );

	Messenger->Broadcast< FTacticalTurnMessage_LoadTactical >( );
}

void ATacticalTurnRuleset::LoadTactical_Tick( float DeltaT )
{
	if (!IsWaitingOnVisualization( ))
		GotoState( StateName_Action );
}

void ATacticalTurnRuleset::LoadTactical_End( const FGameplayTag &NextState )
{
}

//*********************************************************************
// Begin Round
//*********************************************************************
void ATacticalTurnRuleset::BeginRound_Begin( const FGameplayTag &PreviousState )
{
	MaybeQueueStateVisualization( );

	Messenger->Broadcast< FTacticalTurnMessage_BeginRound >( );
}

void ATacticalTurnRuleset::BeginRound_Tick( float DeltaT )
{
	if (!IsWaitingOnVisualization( ))
		GotoState( StateName_PreTurn );
}

void ATacticalTurnRuleset::BeginRound_End( const FGameplayTag &NextState )
{
}

//*********************************************************************
// PreTurn
//*********************************************************************
void ATacticalTurnRuleset::PreTurn_Begin( const FGameplayTag &PreviousState )
{
	MaybeQueueStateVisualization( );

	Messenger->Broadcast< FTacticalTurnMessage_PreTurn >( );
}

void ATacticalTurnRuleset::PreTurn_Tick( float DeltaT )
{
	if (!IsWaitingOnVisualization( ))
		GotoState( StateName_BeginTurn );
}

void ATacticalTurnRuleset::PreTurn_End( const FGameplayTag &NextState )
{
}

//*********************************************************************
// Begin Turn
//*********************************************************************
void ATacticalTurnRuleset::BeginTurn_Begin( const FGameplayTag &PreviousState )
{
	MaybeQueueStateVisualization( );

	Messenger->Broadcast< FTacticalTurnMessage_BeginTurn >( );

	// TODO: Only do this for the Human Player - maybe not the same time the tactical start??
	// QueuedSaveCheckpoints.Add( TurnStartCheckpointName );
}

void ATacticalTurnRuleset::BeginTurn_Tick( float DeltaT )
{
	if (!IsWaitingOnVisualization( ))
		GotoState( StateName_Action );
}

void ATacticalTurnRuleset::BeginTurn_End( const FGameplayTag &NextState )
{
}

//*********************************************************************
// Player Action
//*********************************************************************
void ATacticalTurnRuleset::Action_Begin( const FGameplayTag &PreviousState )
{
	MaybeQueueStateVisualization( );

	Messenger->Broadcast< FTacticalTurnMessage_UnitAction >( );
}

void ATacticalTurnRuleset::Action_Tick( float DeltaT )
{
	if (!IsWaitingOnVisualization( ) && !QueuedSaveCheckpoints.IsEmpty( ))
	{
		const auto OnCheckpointComplete = FCreateCheckpointComplete::CreateLambda( [ Checkpoints = QueuedSaveCheckpoints ]( const UObject *WorldContext, const UUpliftCampaignSave *CheckpointData, bool Success )
		{
			if (ensureAlways( Success ))
			{
				const auto SaveSubsystem = UUpliftCampaignSaveSubsystem::GetSubsystem( WorldContext );
				check( SaveSubsystem != nullptr );

				if (Checkpoints.Contains( TacticalStartCheckpointName ))
					SaveSubsystem->TacticalStartCheckpoint = CheckpointData;
				// TODO: Turn Start Checkpoint

				for (const auto &CP : Checkpoints)
					UUpliftCampaignSaveUtilities::SaveCheckpointToSlot_Async( WorldContext, CheckpointData, CP, 0, ESaveGameType::Auto );
			}
		} );

		UUpliftCampaignSaveUtilities::CreateCheckpointSave_Async( this, OnCheckpointComplete );
		QueuedSaveCheckpoints.Empty( );
	}
}

void ATacticalTurnRuleset::Action_End( const FGameplayTag &NextState )
{
}

//*********************************************************************
// Start Visualization
//*********************************************************************
void ATacticalTurnRuleset::StartVisualization_Begin( const FGameplayTag &PreviousState )
{
}

void ATacticalTurnRuleset::StartVisualization_Tick( float DeltaT )
{
	if (!IsWaitingOnVisualization( ))
		GotoState( StateName_EndVisualization );
}

void ATacticalTurnRuleset::StartVisualization_End( const FGameplayTag &NextState )
{
}

//*********************************************************************
// End Visualization
//*********************************************************************
void ATacticalTurnRuleset::EndVisualization_Begin( const FGameplayTag &PreviousState )
{
}

void ATacticalTurnRuleset::EndVisualization_Tick( float DeltaT )
{
	const bool bTurnComplete = false; // TODO: End of Turn tracking for reals
	
	if (bTurnComplete)
		GotoState( StateName_EndTurn );
	else
		GotoState( StateName_Action );
}

void ATacticalTurnRuleset::EndVisualization_End( const FGameplayTag &NextState )
{
}

//*********************************************************************
// End Turn
//*********************************************************************
void ATacticalTurnRuleset::EndTurn_Begin( const FGameplayTag &PreviousState )
{
	MaybeQueueStateVisualization( );

	Messenger->Broadcast< FTacticalTurnMessage_EndTurn >( );
}

void ATacticalTurnRuleset::EndTurn_Tick( float DeltaT )
{
	if (IsWaitingOnVisualization( ))
		return;

	const auto BattleData = ADS_BattleData::GetSingleton( this );
	const bool bActionPhaseComplete = false; // TODO: End of Action Phase tracking for reals

	if (bActionPhaseComplete || BattleData->bMissionComplete)
		GotoState( StateName_PreCombat );
	else
		GotoState( StateName_PreTurn );
}

void ATacticalTurnRuleset::EndTurn_End( const FGameplayTag &NextState )
{
}

//*********************************************************************
// Pre Combat
//*********************************************************************
void ATacticalTurnRuleset::PreCombat_Begin( const FGameplayTag &PreviousState )
{
	MaybeQueueStateVisualization( );

	Messenger->Broadcast< FTacticalTurnMessage_PreCombat >( );
}

void ATacticalTurnRuleset::PreCombat_Tick( float DeltaT )
{
	if (IsWaitingOnVisualization( ))
		return;

	const auto BattleData = ADS_BattleData::GetSingleton( this );
	if (BattleData->bMissionComplete)
		GotoState( StateName_EndCombat );
	else
		GotoState( StateName_BeginCombat );
}

void ATacticalTurnRuleset::PreCombat_End( const FGameplayTag &NextState )
{
}

//*********************************************************************
// Begin Combat
//*********************************************************************
void ATacticalTurnRuleset::BeginCombat_Begin( const FGameplayTag &PreviousState )
{
	MaybeQueueStateVisualization( );

	Messenger->Broadcast< FTacticalTurnMessage_BeginCombat >( );
}

void ATacticalTurnRuleset::BeginCombat_Tick( float DeltaT )
{
	if (!IsWaitingOnVisualization( ))
		GotoState( StateName_EndCombat );
}

void ATacticalTurnRuleset::BeginCombat_End( const FGameplayTag &NextState )
{
}

//*********************************************************************
// End Combat
//*********************************************************************
void ATacticalTurnRuleset::EndCombat_Begin( const FGameplayTag &PreviousState )
{
	MaybeQueueStateVisualization( );

	Messenger->Broadcast< FTacticalTurnMessage_EndCombat >( );
}

void ATacticalTurnRuleset::EndCombat_Tick( float DeltaT )
{
	if (!IsWaitingOnVisualization( ))
		GotoState( StateName_EndRound );
}

void ATacticalTurnRuleset::EndCombat_End( const FGameplayTag &NextState )
{
}

//*********************************************************************
// End Round
//*********************************************************************
void ATacticalTurnRuleset::EndRound_Begin( const FGameplayTag &PreviousState )
{
	MaybeQueueStateVisualization( );

	Messenger->Broadcast< FTacticalTurnMessage_EndRound >( );
}

void ATacticalTurnRuleset::EndRound_Tick( float DeltaT )
{
	const auto BattleData = ADS_BattleData::GetSingleton( this );
	const bool bTacticalComplete = BattleData->bMissionComplete;

	if (bTacticalComplete)
		GotoState( StateName_EndTactical );
	else
		GotoState( StateName_BeginRound );
}

void ATacticalTurnRuleset::EndRound_End( const FGameplayTag &NextState )
{
}

//*********************************************************************
// End Tactical
//*********************************************************************
void ATacticalTurnRuleset::EndTactical_Begin( const FGameplayTag &PreviousState )
{
	MaybeQueueStateVisualization( );

	Messenger->Broadcast< FTacticalTurnMessage_EndTactical >( );
}

void ATacticalTurnRuleset::EndTactical_Tick( float DeltaT )
{
	if (IsWaitingOnVisualization( ) /*|| USRPGSaveGameUtilities::AnyAsyncSaveTasksPending( this )*/)
		return;
	
	const auto BattleData = ADS_BattleData::GetSingleton( this );

	if (BattleData->TacticalMode == ETacticalMode::PIE)
	{
		const auto PlayerController = UGameplayStatics::GetPlayerController( this, 0 );
		PlayerController->ConsoleCommand( "quit" );

		return;
	}

	const auto Settings = GetDefault< UCampaignSettings >( );

	if (BattleData->TacticalMode == ETacticalMode::Simulator)
	{
		const auto ShellPath = Settings->ShellLevel.GetLongPackageFName( );
		UGameplayStatics::OpenLevel( this, ShellPath );
		
		return;
	}

	ACampaignGameMode::TransitionToNewGameplayLevel( this, Settings->StrategyLevel );
}

void ATacticalTurnRuleset::EndTactical_End( const FGameplayTag &NextState )
{
}

//*********************************************************************
// Other Ruleset Utilities
//*********************************************************************

void ATacticalTurnRuleset::MaybeQueueStateVisualization( )
{
	const auto VisType = StateVisualizations.Find( GetCurrentState( ) );
	if (VisType == nullptr)
		return;

	VisManager->StartVisualization< UTacticalRulesetVis >( *VisType );
}

bool ATacticalTurnRuleset::IsWaitingOnVisualization( ) const
{
	return VisManager->IsBusy( );
}

//*********************************************************************
// Console Commands
//*********************************************************************

#include "Misc/ExecSF.h"

struct FTacticalTurnExec : public FExecSF
{
	FTacticalTurnExec( )
	{
		AddExec( TEXT( "Uplift.Tactical.WinMission" ), TEXT( "Win mission." ), FExecDelegate::CreateStatic( &FTacticalTurnExec::EndMission, true ) );
		AddExec( TEXT( "Uplift.Tactical.FailMission" ), TEXT( "Fail mission." ), FExecDelegate::CreateStatic(  &FTacticalTurnExec::EndMission, false ) );

		AddExec( TEXT( "Uplift.Tactical.EndTurn" ), TEXT( "Fail mission." ), FExecDelegate::CreateStatic(  &FTacticalTurnExec::EndTurn ) );
	}
	
	static void EndMission( const UWorld *World, const TCHAR *Cmd, FOutputDevice &Ar, bool Win )
	{
		const auto TurnRuleset = ATacticalTurnRuleset::GetSingleton( World );

		if (TurnRuleset == nullptr)
		{
			Ar.Log( TEXT( "Command only available in Tactical Mode" ) );
			return;
		}

		if (!TurnRuleset->IsInState( ATacticalTurnRuleset::StateName_Action ))
		{
			Ar.Log( TEXT( "Turn Ruleset not in a valid state to end the mission" ) );
			return;
		}

		ADS_BattleData::EndMission( World, Win );

		TurnRuleset->EndCurrentTurn( );
	}

	static void EndTurn( const UWorld *World, const TCHAR *Cmd, FOutputDevice &Ar )
	{
		const auto TurnRuleset = ATacticalTurnRuleset::GetSingleton( World );

		if (TurnRuleset == nullptr)
		{
			Ar.Log( TEXT( "Command only available in Tactical Mode" ) );
			return;
		}

		TurnRuleset->EndCurrentTurn( );
	}

} GTacticalTurnExec;
