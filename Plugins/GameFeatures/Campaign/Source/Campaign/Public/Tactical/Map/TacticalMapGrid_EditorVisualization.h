// Copyright Russell Aasland. All Rights Reserved.

#pragma once

#include "Debug/DebugDrawComponent.h"

#include "TacticalMapGrid_EditorVisualization.generated.h"

// Editor visualization to show the grid that will be created by a Tactical Extents Actor
UCLASS( Within = TacticalExtents )
class CAMPAIGN_API UTacticalMapGrid_EditorVisualization : public UDebugDrawComponent
{
	GENERATED_BODY( )
public:
	UTacticalMapGrid_EditorVisualization( );

	// Scene Component API
	FBoxSphereBounds CalcBounds( const FTransform& LocalToWorld ) const override;
	bool ShouldRecreateProxyOnUpdateTransform( ) const override { return true; }
protected:
	// Debug Draw Component API
	FDebugRenderSceneProxy* CreateDebugSceneProxy( ) override;
};