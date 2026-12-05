
#pragma once

#include "Messenger/MessageTypes.h"

#include "TacticalTurnMessages.generated.h"

// Base message type for messages related to the tactical turn ruleset
USTRUCT( BlueprintType )
struct FTacticalTurnMessage : public FSf_Message_Immediate
{
	GENERATED_BODY( )
public:
};
SET_MESSAGE_TYPE_AS_ABSTRACT( FTacticalTurnMessage )

// Message indicating that a new tactical game is being created for play
USTRUCT( BlueprintType )
struct FTacticalTurnMessage_CreateTactical : public FTacticalTurnMessage
{
	GENERATED_BODY( )
public:
};

// Message indicating that a prior tactical game is being loaded from a save game
USTRUCT( BlueprintType )
struct FTacticalTurnMessage_LoadTactical : public FTacticalTurnMessage
{
	GENERATED_BODY( )
public:
};

// Message indicating that a tactical game has come to a close and a transition to the next level is about to occur
USTRUCT( BlueprintType )
struct FTacticalTurnMessage_EndTactical : public FTacticalTurnMessage
{
	GENERATED_BODY( )
public:
};

// Base type for messages indicating a change in the status of a single round (player turns & combat) of tactical gameplay
USTRUCT( BlueprintType )
struct FTacticalTurnMessage_RoundChange : public FTacticalTurnMessage
{
	GENERATED_BODY( )
public:
};
SET_MESSAGE_TYPE_AS_ABSTRACT( FTacticalTurnMessage_RoundChange )

// Message indicating the beginning of a new round of tactical gameplay
USTRUCT( BlueprintType )
struct FTacticalTurnMessage_BeginRound : public FTacticalTurnMessage_RoundChange
{
	GENERATED_BODY( )
public:
};

// Message indicating the end of a round of tactical gameplay
USTRUCT( BlueprintType )
struct FTacticalTurnMessage_EndRound : public FTacticalTurnMessage_RoundChange
{
	GENERATED_BODY( )
public:
};

// Base type for messages indicating a change the status of a player turn
USTRUCT( BlueprintType )
struct FTacticalTurnMessage_TurnChange : public FTacticalTurnMessage
{
	GENERATED_BODY( )
public:
};
SET_MESSAGE_TYPE_AS_ABSTRACT( FTacticalTurnMessage_TurnChange )

// Message indicating a player turn is about to begin (a helpful hook for ordering changes against 'Begin Turn' messages)
USTRUCT( BlueprintType )
struct FTacticalTurnMessage_PreTurn : public FTacticalTurnMessage_TurnChange
{
	GENERATED_BODY( )
public:
};

// Message indicating a player turn is beginning
USTRUCT( BlueprintType )
struct FTacticalTurnMessage_BeginTurn : public FTacticalTurnMessage_TurnChange
{
	GENERATED_BODY( )
public:
};

// Message indicating a player turn is ending
USTRUCT( BlueprintType )
struct FTacticalTurnMessage_EndTurn : public FTacticalTurnMessage_TurnChange
{
	GENERATED_BODY( )
public:
};

// Base type of messages indicating a change in the status of the combat phase of the round
USTRUCT( BlueprintType )
struct FTacticalTurnMessage_CombatChange : public FTacticalTurnMessage
{
	GENERATED_BODY( )
public:
};
SET_MESSAGE_TYPE_AS_ABSTRACT( FTacticalTurnMessage_CombatChange )

// Message indicating the combat phase is about to begin (a helpful hook for ordering changes against the 'Begin Combat' message)
USTRUCT( BlueprintType )
struct FTacticalTurnMessage_PreCombat : public FTacticalTurnMessage_CombatChange
{
	GENERATED_BODY( )
public:
};

// Message indicating the combat phase of a round is beginning
USTRUCT( BlueprintType )
struct FTacticalTurnMessage_BeginCombat : public FTacticalTurnMessage_CombatChange
{
	GENERATED_BODY( )
public:
};

// Message indicating the combat phase of a round is ending
USTRUCT( BlueprintType )
struct FTacticalTurnMessage_EndCombat : public FTacticalTurnMessage_CombatChange
{
	GENERATED_BODY( )
public:
};

// Message indicating the start of the Action phase (player control gained after a visualization has completed)
USTRUCT( BlueprintType )
struct FTacticalTurnMessage_UnitAction : public FTacticalTurnMessage
{
	GENERATED_BODY( )
public:
};