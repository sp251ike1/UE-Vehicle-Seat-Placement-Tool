//MSV_TabFactory_Viewport.h
#pragma once

#include "CoreMinimal.h"
#include "WorkflowOrientedApp/WorkflowTabFactory.h"
#include "MSV_Viewport.h"

//tab factory responsible for creating the 3d viewport tab
//used by MSV_AppMode to register the tab and MSV_EditorApp to access the viewport widget

class MSV_TabFactory_Viewport : public FWorkflowTabFactory
{
	public:
		//constructor
		//passes application in so it can access object and other things in there
		MSV_TabFactory_Viewport(TSharedPtr<class MSV_EditorApp> app);

		//spawns the actua widget when the tab is opened
		virtual TSharedRef<SWidget> CreateTabBody(const FWorkflowTabSpawnInfo& info) const override;
		//tool tip text shown in the editor tab UI
		virtual FText GetTabToolTipText(const FWorkflowTabSpawnInfo& info) const override;

		//returns the created viewport widget (used by MSV_EditorApp)
		TSharedPtr<MSV_Viewport> GetViewportInstance() const; //Optional getter if needed


	private:
		//soft pointer to the app so we can access assets and state
		TWeakPtr<class MSV_EditorApp> _App;
		//stores actual viewport created by tab
		//what is mutable?
		mutable TSharedPtr<MSV_Viewport> _ViewportInstance; //<-- why isn't this class?

};