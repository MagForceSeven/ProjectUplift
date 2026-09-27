// Copyright Russell Aasland. All Rights Reserved.

#pragma once

#include "ModularActor.h"
#include "Misc/FiniteStateMachine.h"
#include "Templates/ActorSingletonAccessor.h"

#include "NativeGameplayTags_SF.h"

#include "TacticalTurnRuleset.generated.h"

// Ruleset controlling the overall turn order, arbitrating the which player should be executing orders
UCLASS( Abstract, Blueprintable )
class CAMPAIGN_API ATacticalTurnRuleset : public AModularActor, public FFiniteStateMachine, public TActorSingletonAccessors< ATacticalTurnRuleset >
{
	GENERATED_BODY( )
public:
	ATacticalTurnRuleset( );

	// Actor API
	void Tick( float DeltaTime ) override;

	// Trigger the start of the ruleset for a new tactical game
	void HandleNewTacticalSession( void );

	// Trigger the start of the ruleset after loading a save game
	void HandleLoadedTacticalSession( void );

	// Trigger the end of the current player turn
	void EndCurrentTurn( void );
	
	// End the active player's turn
	UFUNCTION( BlueprintCallable, Category = "Tactical Turn Ruleset", meta = (WorldContext = "WorldContext") )
	static void EndCurrentTurn( const UObject *WorldContext );

	// Names for the states of the finite state machine
	UE_DECLARE_GAMEPLAY_TAG_SCOPED( StateName_CreateTactical );
	UE_DECLARE_GAMEPLAY_TAG_SCOPED( StateName_LoadTactical );
	UE_DECLARE_GAMEPLAY_TAG_SCOPED( StateName_BeginRound );
	UE_DECLARE_GAMEPLAY_TAG_SCOPED( StateName_PreTurn );
	UE_DECLARE_GAMEPLAY_TAG_SCOPED( StateName_BeginTurn );
	UE_DECLARE_GAMEPLAY_TAG_SCOPED( StateName_Action );
	UE_DECLARE_GAMEPLAY_TAG_SCOPED( StateName_StartVisualization );
	UE_DECLARE_GAMEPLAY_TAG_SCOPED( StateName_EndVisualization );
	UE_DECLARE_GAMEPLAY_TAG_SCOPED( StateName_EndTurn );
	UE_DECLARE_GAMEPLAY_TAG_SCOPED( StateName_PreCombat );
	UE_DECLARE_GAMEPLAY_TAG_SCOPED( StateName_BeginCombat );
	UE_DECLARE_GAMEPLAY_TAG_SCOPED( StateName_EndCombat );
	UE_DECLARE_GAMEPLAY_TAG_SCOPED( StateName_EndRound );
	UE_DECLARE_GAMEPLAY_TAG_SCOPED( StateName_EndTactical );

protected:
	// StateName_CreateTactical state machine functions
	void CreateTactical_Begin( const FGameplayTag &PreviousState );
	void CreateTactical_Tick( float DeltaT );
	void CreateTactical_End( const FGameplayTag &NextState );

	// StateName_LoadTactical state machine functions
	void LoadTactical_Begin( const FGameplayTag &PreviousState );
	void LoadTactical_Tick( float DeltaT );
	void LoadTactical_End( const FGameplayTag &NextState );

	// StateName_BeginRound state machine functions
	void BeginRound_Begin( const FGameplayTag &PreviousState );
	void BeginRound_Tick( float DeltaT );
	void BeginRound_End( const FGameplayTag &NextState );

	// StateName_PreTurn state machine functions
	void PreTurn_Begin( const FGameplayTag &PreviousState );
	void PreTurn_Tick( float DeltaT );
	void PreTurn_End( const FGameplayTag &NextState );

	// StateName_BeginTurn state machine functions
	void BeginTurn_Begin( const FGameplayTag &PreviousState );
	void BeginTurn_Tick( float DeltaT );
	void BeginTurn_End( const FGameplayTag &NextState );

	// StateName_Action state machine functions
	void Action_Begin( const FGameplayTag &PreviousState );
	void Action_Tick( float DeltaT );
	void Action_End( const FGameplayTag &NextState );

	// StateName_StartVisualization state machine functions
	void StartVisualization_Begin( const FGameplayTag &PreviousState );
	void StartVisualization_Tick( float DeltaT );
	void StartVisualization_End( const FGameplayTag &NextState );

	// StateName_EndVisualization state machine functions
	void EndVisualization_Begin( const FGameplayTag &PreviousState );
	void EndVisualization_Tick( float DeltaT );
	void EndVisualization_End( const FGameplayTag &NextState );

	// StateName_EndTurn state machine functions
	void EndTurn_Begin( const FGameplayTag &PreviousState );
	void EndTurn_Tick( float DeltaT );
	void EndTurn_End( const FGameplayTag &NextState );

	// StateName_PreCombat state machine functions
	void PreCombat_Begin( const FGameplayTag &PreviousState );
	void PreCombat_Tick( float DeltaT );
	void PreCombat_End( const FGameplayTag &NextState );

	// StateName_BeginCombat state machine functions
	void BeginCombat_Begin( const FGameplayTag &PreviousState );
	void BeginCombat_Tick( float DeltaT );
	void BeginCombat_End( const FGameplayTag &NextState );

	// StateName_EndCombat state machine functions
	void EndCombat_Begin( const FGameplayTag &PreviousState );
	void EndCombat_Tick( float DeltaT );
	void EndCombat_End( const FGameplayTag &NextState );

	// StateName_EndRound state machine functions
	void EndRound_Begin( const FGameplayTag &PreviousState );
	void EndRound_Tick( float DeltaT );
	void EndRound_End( const FGameplayTag &NextState );

	// StateName_EndTactical state machine functions
	void EndTactical_Begin( const FGameplayTag &PreviousState );
	void EndTactical_Tick( float DeltaT );
	void EndTactical_End( const FGameplayTag &NextState );

	// Check the state of the visualization process
	[[nodiscard]] bool IsWaitingOnVisualization( void ) const;
};
