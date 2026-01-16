//MSV_TabFactory_Viewport.cpp
#include "MSV_TabFactory_Viewport.h"
#include "MSV_EditorApp.h"
#include "MSVEditor_Asset.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/Text/STextBlock.h"
#include "Widgets/Layout/SBorder.h"
#include "MSV_Viewport.h"


#define LOCTEXT_NAMESPACE "MSVEditorViewport"

//constructor
MSV_TabFactory_Viewport::MSV_TabFactory_Viewport(TSharedPtr<class MSV_EditorApp> app) : FWorkflowTabFactory(FName("ViewportTab"), app)
{
	_App = app;
	TabLabel = LOCTEXT("ViewportTab", "Vehicle Viewport");
	ViewMenuDescription = LOCTEXT("ViewportTabDescription", "3D Vehicle and Seat Placement");
	ViewMenuTooltip = LOCTEXT("Tooltip", "Show the vehicle preview");
}

//this a virtual function from FWorkflowTabFactory
//not a UFunction because this is slate, editor C++, not exposed to blueprints or runtime reflection
//creates the actual viewport tab content
TSharedRef<SWidget> MSV_TabFactory_Viewport::CreateTabBody(const FWorkflowTabSpawnInfo& Info) const
{
	UE_LOG(LogTemp, Warning, TEXT("TabFactory_Viewport CreateTabBody STARTED"));
	//SNew = Slate macro that...
	//creates a NEW (SNew) MSV_Viewport object (custom SEditorViewport subclass)
	//calls its Construct() method
	//Wraps it in a TSharedRef<>
	//stores it in _ViewportInstance (which is a TSharedPtr)
	_ViewportInstance = SNew(MSV_Viewport);
	//Notify the editor app about the created viewport widget
	TSharedPtr<MSV_EditorApp> PinnedApp = _App.Pin();	// Pin the TWeakPtr to get a TSharedPtr
	if (PinnedApp.IsValid())
	{
		// Now you can use Get() on the PinnedApp (TSharedPtr)
		// const_cast is still needed because CreateTabBody is const
		// Cast to the non-const version to modify it
		const_cast<MSV_EditorApp*>(PinnedApp.Get())->SetViewportWidget(_ViewportInstance);
	}
	return _ViewportInstance.ToSharedRef();
}


FText MSV_TabFactory_Viewport::GetTabToolTipText(const FWorkflowTabSpawnInfo& info) const
{
	return FText::FromString(TEXT("View the vehicle"));
}

TSharedPtr<MSV_Viewport> MSV_TabFactory_Viewport::GetViewportInstance() const
{
	UE_LOG(LogTemp, Warning, TEXT("TabFactory_Viewport CreateTabBody STARTED"));

	if (!_ViewportInstance.IsValid())
	{
		_ViewportInstance = SNew(MSV_Viewport);
	}
	return _ViewportInstance;
}

