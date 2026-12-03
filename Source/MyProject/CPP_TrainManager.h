// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "Engine/StaticMeshActor.h"
#include "Components/SplineComponent.h"
#include "DrawDebugHelpers.h"
#include <Kismet/KismetMathLibrary.h>
#include "CPP_TrainManager.generated.h"

/**
 * 
 */
UCLASS()
class MYPROJECT_API UCPP_TrainManager : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
	
	static AActor* train;
	static UPrimitiveComponent* locomotive;
	static USplineComponent* spline;

	static float splineUpdateTimer;

	static void MoveTrain(const TArray<AStaticMeshActor*>& planetsArray, FVector trainPos, float forceMultiplier);
	static void RotateTrain();
	static void UpdateSpline(FVector trainPos);

	UFUNCTION(BlueprintCallable)
	static FVector UpdateTrain(const TArray<AStaticMeshActor*> planetsArray, float forceMultiplier);

	UFUNCTION(BlueprintCallable)
	static void Initialize(AActor* train);
};
