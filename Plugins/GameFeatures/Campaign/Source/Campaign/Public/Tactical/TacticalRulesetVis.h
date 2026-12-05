
#pragma once

#include "ActionVis/Visualization.h"

#include "NativeGameplayTags_SF.h"

#include "TacticalRulesetVis.generated.h"

// Type used as the basis for visualizations used by the 'Tactical Turn Ruleset'
UCLASS( Abstract )
class CAMPAIGN_API UTacticalRulesetVis : public UVisualization
{
	GENERATED_BODY( )
public:
	UE_DECLARE_GAMEPLAY_TAG_SCOPED( RulesetPriority );
	
	UTacticalRulesetVis( );
};