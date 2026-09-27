// Copyright Russell Aasland. All Rights Reserved.

#include "Tactical/TacticalGameMode.h"

#include "Tactical/TacticalGameState.h"
#include "Tactical/TacticalPlayerController.h"
#include "Tactical/TacticalPlayerState.h"
#include "Tactical/TacticalHUD.h"
#include "Tactical/TacticalPawn.h"
#include "Tactical/TacticalModeScopeCollection.h"
#include "Tactical/TacticalTurnRuleset.h"

#include "CampaignBundles.h"
#include "Campaign/CampaignGameInstance.h"
#include "Settings/CampaignSettings.h"
#include "Settings/CampaignPIESettings.h"
#include "SaveGames/UpliftCampaignSaveSubsystem.h"
#include "SaveGames/UpliftCampaignSaveUtilities.h"

#include "PersistentDataStore.h"
#include "DataStoreActors/Campaign.h"
#include "DataStoreActors/BattleData.h"
#include "DataStoreActors/GameplayRand.h"
#include "DataStoreActors/TacticalMapGrid.h"

#include "GameFeatures/FeatureContentManager.h"
#include "GameFeatures/StarfireFeatureData.h"
#include "GameFeatures/Actions/GameFeatureAction_UpliftCampaign.h"

#include "Components/GameModeViewModels.h"
#include "UI/ViewModels/TacticalPlayerVM.h"

#include "Messenger/Messenger.h"

// Engine
#include "Kismet/GameplayStatics.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(TacticalGameMode)

UE_DEFINE_GAMEPLAY_TAG_COMMENT( ATacticalGameMode::WorldType_Tactical, "World.Type.Gameplay.Tactical", "A world supporting the tactical detailed gameplay." );

ATacticalGameMode::ATacticalGameMode( )
{
	GameStateClass = ATacticalGameState::StaticClass( );
	PlayerControllerClass = ATacticalPlayerController::StaticClass( );
	PlayerStateClass = ATacticalPlayerState::StaticClass( );
	DefaultPawnClass = ATacticalPawn::StaticClass( );
	HUDClass = ATacticalHUD::StaticClass( );

	GameModeBundles.Push( CampaignBundles::Tactical );

	DefaultViewModels->DefaultViewModels.Push( UTacticalPlayerVM::StaticClass( ) );
}

void ATacticalGameMode::InitializeCommon( )
{
	Super::InitializeCommon( );

	const auto ScopeCollection = GetWorld( )->SpawnActor< ATacticalModeScopeCollection >( ); 
}

void ATacticalGameMode::InitializeForQuickPlay( )
{
	Super::InitializeForQuickPlay( );

	const auto DataStore = UPersistentDataStore::GetSubsystem( this );
	check( DataStore != nullptr );

	const auto CampaignInstance = UCampaignGameInstance::GetSubsystem( this );
	check( CampaignInstance != nullptr );

	const auto BattleData = DataStore->SpawnSingleton< ADS_BattleData >( );
	const auto CampaignState = ADS_Campaign::GetSingleton( this );

	if (CampaignInstance->SimulationSettings != nullptr)
		BattleData->TacticalMode = ETacticalMode::Simulator;
	else
		BattleData->TacticalMode = ETacticalMode::PIE;

	const auto PIESettings = GetDefault< UCampaignPIESettings >( );

	for (const auto &HeroSpec : PIESettings->AdditionalRoster)
	{
		if (!HeroSpec.IsValid( ))
			continue;

		const auto Hero = ADS_Hero::SpawnHero( this, HeroSpec );
		CampaignState->AddToRoster( Hero );
		BattleData->Squad.Push( Hero );

		if (BattleData->Squad.Num( ) >= CampaignState->SquadSize)
			break;
	}

	// If we still don't have enough characters, spawn heroes from the new game initial roster
	if (BattleData->Squad.Num( ) < CampaignState->SquadSize)
	{
		const auto GameplayRand = ADS_GameplayRand::GetSingleton( this );

		const auto CampaignSettings = GetDefault< UCampaignSettings >( );
		auto CampaignRoster = CampaignSettings->InitialRoster;
		
		while ((BattleData->Squad.Num( ) < CampaignState->SquadSize) && !CampaignRoster.IsEmpty())
		{
			const auto RandElement = GameplayRand->RemoveRandom( CampaignRoster );

			const auto Hero = ADS_Hero::SpawnHero( this, RandElement );
			CampaignState->AddToRoster( Hero );
			BattleData->Squad.Push( Hero );
		}
	}

	TransitionIntoMode( );
}

void ATacticalGameMode::TransitionIntoMode( )
{
	Super::TransitionIntoMode( );

	const auto BattleData = ADS_BattleData::GetSingleton( this );
	check( BattleData != nullptr );
	check( !BattleData->Squad.IsEmpty( ) );

	const auto CampaignState = ADS_Campaign::GetSingleton( this );

	ensureAlways( BattleData->Squad.Num( ) == CampaignState->SquadSize );

	const auto DataStore = UPersistentDataStore::GetSubsystem( this );
	check( DataStore != nullptr );

	const auto Grid = DataStore->SpawnSingleton< ADS_TacticalMapGrid >( true );
	Grid->OnCreate( );
	Grid->FinishSpawning( FTransform::Identity );

	// ---------------------------------------------------------------------------------------------------------------
	//   Allow the active features to add to the configuration of the new tactical session
	const auto FeaturesManager = UFeatureContentManager::GetSubsystem( this ); check( FeaturesManager != nullptr );
	const auto ActiveFeatures = FeaturesManager->GetEnabledFeatures( );

	const auto World = GetWorld( );
	for (const auto Feature : ActiveFeatures)
	{
		if (!ensureAlways( Feature != nullptr ))
			continue;

		for (const auto Action : Feature->GetActions( ))
		{
			const auto CampaignAction = Cast< UGameFeatureAction_UpliftCampaign >( Action );
			if (CampaignAction == nullptr)
				continue;

			CampaignAction->OnStartTactical( World );			
		}
	}

	const auto TurnRuleset = ATacticalTurnRuleset::GetSingleton( this );
	check( TurnRuleset != nullptr );
	
	TurnRuleset->HandleNewTacticalSession( );
}

void ATacticalGameMode::GameModeReady( )
{
	Super::GameModeReady( );

	const auto TurnRuleset = ATacticalTurnRuleset::GetSingleton( this );
	if (!ensureAlwaysMsgf( TurnRuleset != nullptr, TEXT( "Failed to find Turn Ruleset instance." ) ))
	{
		const auto PlayerController = UGameplayStatics::GetPlayerController( this, 0 );
		PlayerController->ConsoleCommand( "quit" );

		return;
	}

	UStarfireMessenger::GetSubsystem( this )->Broadcast< FMessage_TacticalModeReady >( );

	// TODO: Move this to someplace else as more tactical structure is put into place
	const auto OnCheckpointComplete = FCreateCheckpointComplete::CreateLambda( [ ]( const UObject *WorldContext, const UUpliftCampaignSave *CheckpointData, bool Success )
	{
		if (ensureAlways( Success ))
		{
			const auto SaveSubsystem = UUpliftCampaignSaveSubsystem::GetSubsystem( WorldContext );
			check( SaveSubsystem != nullptr );

			SaveSubsystem->TacticalStartCheckpoint = CheckpointData;

			UUpliftCampaignSaveUtilities::SaveCheckpointToSlot_Async( WorldContext, SaveSubsystem->TacticalStartCheckpoint, "TacticalStart", 0, ESaveGameType::Auto );
		}
	});

	if (UUpliftCampaignSaveSubsystem::GetSaveGameLoadingType( this ) == EExecGameLoading::LevelTransition)
		UUpliftCampaignSaveUtilities::CreateCheckpointSave_Async( this, OnCheckpointComplete );

	const auto SessionType = UUpliftCampaignSaveSubsystem::GetSaveGameLoadingType( this );
	if (SessionType == EExecGameLoading::SaveGame)
		TurnRuleset->HandleLoadedTacticalSession( );
}

void ATacticalGameMode::PreTransitionOutOfMode( )
{
	Super::PreTransitionOutOfMode( );

	const auto SaveSubsystem = UUpliftCampaignSaveSubsystem::GetSubsystem( this );
	check( SaveSubsystem != nullptr );

	SaveSubsystem->TacticalStartCheckpoint = nullptr;
}

TSet< FPrimaryAssetId > ATacticalGameMode::GatherAssetsForModeBundles( void ) const
{
	auto Assets = Super::GatherAssetsForModeBundles( );

	const auto BattleData = ADS_BattleData::GetSingleton( this );
	check( BattleData != nullptr );

	Assets.Append( IGameModeAssetProvider::Execute_GatherAssetsForModeBundles( BattleData, WorldType_Tactical ) );

	return Assets;
}
