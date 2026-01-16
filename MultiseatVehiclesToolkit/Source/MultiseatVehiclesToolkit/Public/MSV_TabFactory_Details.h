//MSV_TabFactory_Details.h
#pragma once

#include "CoreMinimal.h"
#include "WorkflowOrientedApp/WorkflowTabFactory.h"

/**
 * Tab factory for the Properties/Details panel.
 * Displays editable properties of the editor asset using SDetailsView.
 * creates custom UI panel for editing vehicle asset
 */

class MSV_TabFactory_Details : public FWorkflowTabFactory
{
	public:
		//constructor
		MSV_TabFactory_Details(TSharedPtr<class MSV_EditorApp> app);
		virtual TSharedRef<SWidget> CreateTabBody(const FWorkflowTabSpawnInfo& info) const override;
		virtual FText GetTabToolTipText(const FWorkflowTabSpawnInfo& info) const override;
	
	private:
		TWeakPtr<MSV_EditorApp> App;
};
