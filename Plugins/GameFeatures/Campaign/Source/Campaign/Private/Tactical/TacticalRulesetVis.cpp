
#include "Tactical/TacticalRulesetVis.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(TacticalRulesetVis)

UE_DEFINE_GAMEPLAY_TAG_COMMENT( UTacticalRulesetVis::RulesetPriority, "Vis.Priority.Ruleset", "The priority assigned to visualizations created for Ruleset visualizations." );

UTacticalRulesetVis::UTacticalRulesetVis( )
{
	VisPriority = RulesetPriority;
}