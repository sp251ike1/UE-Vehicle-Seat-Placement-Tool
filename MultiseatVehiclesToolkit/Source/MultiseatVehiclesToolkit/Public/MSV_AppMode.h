//MSV_AppMode.h
#pragma once

#include "CoreMinimal.h"
#include "WorkflowOrientedApp/ApplicationMode.h" //what will be extended in this class
#include "WorkflowOrientedApp/WorkflowTabManager.h"

class MSV_AppMode : public FApplicationMode
{
	public:
		//constructor app mode (called by MSV_EditorApp when setting up modes)
		MSV_AppMode(TSharedPtr<class MSV_EditorApp> app);
		//states what tabs we want in this mode
		//register all tab factories with the tab manager (viewport, details, etc)
		virtual void RegisterTabFactories(TSharedPtr<class FTabManager> inTabManager) override;

		//gives external access to tab layout (used by InitAssetEditor)
		TSharedRef<FTabManager::FLayout> GetLayout() const 
		{ 
			return TabLayout.ToSharedRef(); 
		}

		virtual void PreDeactivateMode() override;
		virtual void PostActivateMode() override;

	private:
		//the app, soft ref back to app toolkit
		TWeakPtr<class MSV_EditorApp> _App;
		//list of tab factories associated with this mode
		//where we register available tabs for this mode
		FWorkflowAllowedTabSet _Tabs;
};