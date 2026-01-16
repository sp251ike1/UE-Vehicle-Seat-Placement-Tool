//MSV_EditorApp.cpp
#include "MSV_EditorApp.h"
#include "MSV_AppMode.h"
#include "MSVEditor_Asset.h"
#include "MSV_Viewport.h"
#include "MSV_TabFactory_Viewport.h"
#include "MSV_TabFactory_Details.h"

//--------VARIABLES-------//
//inObject = Type UObject, pointer to the asset being edited (MEMORY ADDRESS)
//objectsToEdit = Type TArray<UObject*>, array of pointers to the objects for the editor to work on (NAME)
//NOTE: inObject & objectsToEdit are the same thing (1 is memory address, other is name)

//the application
void MSV_EditorApp::RegisterTabSpawners(const TSharedRef<class FTabManager>& tabManager)
{
	//tab manager gets passed in
	//allows tabs to appear in layout
	FWorkflowCentricApplication::RegisterTabSpawners(tabManager);
}

//InitMSVEditor - main entry point to launch editor
//1. pass in & store asset to be edited (AssetToEdit)
//2. prepare the objects array
//3. Create tab factores BUT NOT create the actual tabs/widgets yet
//4. create custom app mode, pass in editor app ref
//5. call UE's base editor setup 
//6. set current app mode (activates layout)
//7. PostInitAssetEditor - binds mesh change delegate so viewport can be updated later
void MSV_EditorApp::InitMSVEditor(const EToolkitMode::Type mode, const TSharedPtr<class IToolkitHost>& initToolkitHost, UObject* inObject)
{
	//1. initialize, asset/object to edit gets passed in. store asset being edited. Set the asset to edit

	UE_LOG(LogTemp, Warning, TEXT("InObject pointer = %p (%s)"), inObject, *inObject->GetName());

	//AssetToEdit = stored reference to asset to be edited
	AssetToEdit = Cast<UMSVEditor_Asset>(inObject);
	UE_LOG(LogTemp, Warning, TEXT("AssetToEdit pointer = %p (%s)"), AssetToEdit, *AssetToEdit->GetName());


	if (!AssetToEdit)
	{
		UE_LOG(LogTemp, Error, TEXT("InitMSVEditor: Cast to UMSVEditor_Asset failed!"));
		return;
	}
	UE_LOG(LogTemp, Warning, TEXT("InitMSVEditor: AssetToEdit = %p (%s)"), AssetToEdit, *AssetToEdit->GetName());


	//2. prepare object array
	//inObject = single instance of editor asset (UMSVEditor_Asset)
	//which contains all data about vehicle (seats, wheels, mesh, etc)
	TArray<UObject*> objectsToEdit;
	objectsToEdit.Add(inObject);
	for (UObject* Obj : objectsToEdit)
	{
		if (Obj)
		{
			UE_LOG(LogTemp, Warning, TEXT("OBJECTSTOEDIT contains: %s"), *Obj->GetName());
			UE_LOG(LogTemp, Warning, TEXT("INOBJECT contains: %p (%s)"), inObject, *inObject->GetName());
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("OBJECTSTOEDIT contains: nullptr"));
		}
	}


	//3. Create tab factories (tabs only spawn when layout is applied)
	ViewportTabFactory = MakeShareable(new MSV_TabFactory_Viewport(SharedThis(this)));
	DetailsTabFactory = MakeShareable(new MSV_TabFactory_Details(SharedThis(this)));


	//4. Create app mode
	//Store a reference to your AppMode so you can grab its layout (AppModeInstance)
	TSharedRef<MSV_AppMode> AppModeInstance = MakeShared<MSV_AppMode>(SharedThis(this));
	AddApplicationMode(TEXT("MSV_AppMode"), AppModeInstance);



	//5. Init the editor 
	//standard ue initialization for asset editors
	InitAssetEditor
	(
		mode,								//Standalone vs docked editor
		initToolkitHost,					//who launched the editor (eg. Level Editor)
		TEXT("MSV_Editor"),					//unique internal app name
		//FTabManager::FLayout::NullLayout,	//no tabs yet (will be added soon)
		AppModeInstance->GetLayout(), //  Use the real layout now
		true,								//use default menu
		true,								//use default toolbar
		objectsToEdit						//the asset your editor is editing (UMSV_Asset)
	);
	


	//registers new application mode (MSV_AppMode) with editor toolkit
	//why was this here, isn't this being done on line 29?
	//AddApplicationMode(TEXT("MSV_AppMode"), MakeShareable(new MSV_AppMode(SharedThis(this))));

	//6. set/activate current application mode
	SetCurrentMode(TEXT("MSV_AppMode"));

	//7. now that everything is ready, bind the delegate
	if (AssetToEdit)
	{
		PostInitAssetEditor();
		UE_LOG(LogTemp, Error, TEXT("InitMSVEditor: AssetToEdit IS VALID!"));
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("InitMSVEditor: AssetToEdit was null after Cast!"));

	}



}

void MSV_EditorApp::PostInitAssetEditor()
{
	//Super::PostInitAssetEditor();

	UE_LOG(LogTemp, Warning, TEXT("PostInitAssetEditor: AssetToEdit = %p"), AssetToEdit);

	UE_LOG(LogTemp, Warning, TEXT("MSV_EditorApp: AssetToEdit pointer = %p"), AssetToEdit);

	//real-time mesh change
	if (!AssetToEdit)
	{
		UE_LOG(LogTemp, Warning, TEXT("PostInitAssetEditor: AssetToEdit is null!"));
		return;
	}

	if (bIsDelegateBound)
	{
		UE_LOG(LogTemp, Warning, TEXT("App, PostInitAssetEditor: Delegate already bound"));
		return;
	}

	bIsDelegateBound = true;
	UE_LOG(LogTemp, Warning, TEXT("EditorApp, PostInitAssetEditor: AssetToEdit = %p (%s)"), AssetToEdit, *AssetToEdit->GetName());
	UE_LOG(LogTemp, Warning, TEXT("EditorApp, PostInitAssetEditor: AssetToEdit = %p"), AssetToEdit);

	//Listener/receiver of OnMeshChanged.Broadcast from MSVEditor_Asset (delegate binding)
	//1. bind to OnMeshChanged
	AssetToEdit->OnMeshChanged.AddLambda([this]()
	{
		UE_LOG(LogTemp, Warning, TEXT("EditorApp: OnMeshChanged delegate called"));

		//following code runs when Broadcast() is called
		if (!AssetToEdit) return;

		USkeletalMesh* Mesh = AssetToEdit->VehicleData.VehicleMesh.LoadSynchronous();
		UE_LOG(LogTemp, Warning, TEXT("EditorApp: Mesh loaded: %s"), *GetNameSafe(Mesh));

		if (ViewportWidget.IsValid())
		{
			//MSV_Viewport -> SetVehicleMesh
			UE_LOG(LogTemp, Warning, TEXT("EditorApp: Viewport is valid"));
			ViewportWidget->SetVehicleMesh(Mesh);
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("EditorApp: ViewportWidget is invalid!"));
		}
	});

	//bind OnSeatsChanged
	AssetToEdit->OnSeatsChanged.AddLambda([this]()
	{
		UE_LOG(LogTemp, Warning, TEXT("EditorApp: OnSeatsChanged delegate called"));
		if (ViewportWidget.IsValid())
		{
			ViewportWidget->RebuildSeatActors(AssetToEdit->VehicleData.Seats);
		}
	});

	//2. Set initial mesh if one exists
	USkeletalMesh* InitialMesh = AssetToEdit->VehicleData.VehicleMesh.LoadSynchronous();
	if (ViewportWidget.IsValid())
	{
		//USkeletalMesh* InitialMesh = AssetToEdit->VehicleData.VehicleMesh.LoadSynchronous();
		ViewportWidget->SetVehicleMesh(InitialMesh);
		UE_LOG(LogTemp, Warning, TEXT("EditorApp: Initial mesh set: %s"), *GetNameSafe(InitialMesh));

	}
}

