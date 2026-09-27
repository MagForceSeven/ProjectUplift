// Copyright Russell Aasland. All Rights Reserved.

#pragma once

#include "ModularActor.h"

#include "MapGridHighlight.generated.h"

// Actor class for an indicator that highlights a single hex grid tile
UCLASS( Blueprintable, Abstract, meta = (DisplayName = "Map Grid Highlight Base") )
class CAMPAIGN_API AMapGridHighlight : public AModularActor
{
	GENERATED_BODY( )
public:
};