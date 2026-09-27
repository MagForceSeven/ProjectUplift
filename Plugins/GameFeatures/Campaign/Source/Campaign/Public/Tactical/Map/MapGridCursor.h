// Copyright Russell Aasland. All Rights Reserved.

#pragma once

#include "Tactical/Map/MapGridHighlight.h"

#include "MapGridCursor.generated.h"

// Enumeration for the active state of the cursor
UENUM( BlueprintType )
enum class ECursorMode : uint8
{
	Hidden,

	Visible,
	Invisible,

	Pathing,
	Friendly,
	Hostile,

	None,

	Invalid,

	Error,
};

// A subtype of tactical highlights that are specifically for showing the cursor state
UCLASS( Abstract )
class CAMPAIGN_API AMapGridCursor : public AMapGridHighlight
{
	GENERATED_BODY( )
public:
	// Updates the tactical cursor to a new visual state based on the active cursor mode
	UFUNCTION( BlueprintImplementableEvent )
	void SetCursorMode( ECursorMode CursorMode );
};