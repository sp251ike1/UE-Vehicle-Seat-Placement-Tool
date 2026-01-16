//MSV_AppMode.cpp
#include "MSV_AppMode.h"
#include "MSV_EditorApp.h"
#include "MSV_TabFactory_Viewport.h"
#include "MSV_TabFactory_Details.h"

//register unique mode name
MSV_AppMode::MSV_AppMode(TSharedPtr<class MSV_EditorApp> app) : FApplicationMode(TEXT("MSV_AppMode"))
{
	UE_LOG(LogTemp, Warning, TEXT("MSV_AppMode constructor STARTED"));

	_App = app;
	//registers all tab factories and put them in tabs list
	//Use pre-created factories from MSV_EditorApp
	//ViewportTab
	//Create the viewport tab factory and register it into this mode's allowed tab set
	if (app->ViewportTabFactory.IsValid())
	{
		_Tabs.RegisterFactory(app->ViewportTabFactory.ToSharedRef());
		UE_LOG(LogTemp, Warning, TEXT("App Mode Registered ViewportTab factory"));
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("ViewportTabFactory is invalid in MSV_AppMode!"));
	}

	//Properties/Details Tab
	if (app->DetailsTabFactory.IsValid())
	{
		_Tabs.RegisterFactory(app->DetailsTabFactory.ToSharedRef());
		UE_LOG(LogTemp, Warning, TEXT("App Mode Registered DetailsTab factory"));
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("DetailsTabFactory is invalid in MSV_AppMode!"));
	}
	
	//define the layout of the tabs
	TabLayout = FTabManager::NewLayout("MSVEditor_DefaultLayout_v3")
		->AddArea
		(
			FTabManager::NewPrimaryArea()
			->SetOrientation(Orient_Horizontal)
			->Split
			(
				FTabManager::NewStack()
				->AddTab("ViewportTab", ETabState::OpenedTab)
				->SetHideTabWell(false)
			)
			->Split
			(
				FTabManager::NewStack()
				->AddTab("DetailsTab", ETabState::OpenedTab)
				->SetHideTabWell(false)
			)
		);
}

//register the tab factories with the global tab manager
void MSV_AppMode::RegisterTabFactories(TSharedPtr<class FTabManager> inTabManager)
{
	UE_LOG(LogTemp, Warning, TEXT("APPMODE: REGISTER TAB FACTORIES"));
	//grab the app instance
	TSharedPtr<MSV_EditorApp> PinnedApp = _App.Pin();
	//push registered tabs (like viewport) into tab manager
	//tell editor to register tabs
	PinnedApp->PushTabFactories(_Tabs);

	//call based method (always required), let base class handle standard behavior
	//ENABLES SPAWNING
	//Iterates through all the tab factories you've registered with _Tabs.
	//For each one, it registers a tab spawner with the FTabManager using the factory’s Tab ID(like "ViewportTab" or "DetailsTab").
	//This tab spawner stores a reference to your CreateTabBody() method from the factory class.
	//calls the associated factory’s CreateTabBody() to actually build the widget and insert it into the editor.
	FApplicationMode::RegisterTabFactories(inTabManager);

}

void MSV_AppMode::PreDeactivateMode()
{
	FApplicationMode::PreDeactivateMode();
}

void MSV_AppMode::PostActivateMode()
{
	FApplicationMode::PostActivateMode();
}