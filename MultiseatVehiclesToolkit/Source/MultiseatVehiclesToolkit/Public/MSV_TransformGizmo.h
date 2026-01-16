#pragma once

#include "EditorGizmos/EditorTransformGizmo.h"
#include "MSV_TransformGizmo.generated.h"

UCLASS()
class UMSV_TransformGizmo : public UEditorTransformGizmo
{
	GENERATED_BODY()
public:
	
	void SetActiveTargetPublic(UTransformProxy* NewTarget);
};