// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Engine/StaticMeshActor.h"
#include "Components/SplineComponent.h"
#include "DrawDebugHelpers.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/KismetSystemLibrary.h"
#include "CPP_TrainManagerActor.generated.h"

USTRUCT()
struct FTrainData
{
	GENERATED_BODY();

public:
	AActor* train;
	UPrimitiveComponent* locomotive;
	USplineComponent* spline;

	TArray<AActor*> wagons;

	bool Initialize(UWorld* world, AActor* train, int wagonsCount, const TSubclassOf<AActor> wagonPrefab);


	void MoveTrain(const TArray<AStaticMeshActor*>& planetsArray, FVector trainPos, float forceMultiplier);
	void RotateTrain();
};

UCLASS()
class MYPROJECT_API ACPP_TrainManagerActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ACPP_TrainManagerActor();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	TArray<FTrainData> trainDatas;

	UPrimitiveComponent* locomotive;
	USplineComponent* spline;

	TArray<AActor*> wagons;

	float splineUpdateTimer;

	bool initializeCompleted, isDead;

	void MoveTrain(UPrimitiveComponent* trainDataLocomotive, FVector trainPos);
	void RotateTrain(UPrimitiveComponent* trainDataLocomotive);
	void UpdateSpline(const FVector trainPos, float deltaTime);
	void UpdateWagons(const FVector trainPos);
	void OnHit(const FVector trainPos);
	void DestroyTrain();

	UFUNCTION(BlueprintCallable)
	void UpdateTrain(float deltaTime);

	UFUNCTION(BlueprintCallable)
	bool Initialize();

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	void CreateTrain();

	UPROPERTY(EditInstanceOnly, BlueprintReadWrite)
	TArray<AStaticMeshActor*> planetsArray;

	UPROPERTY(EditInstanceOnly, BlueprintReadWrite)
	float forceMultiplier;

	UPROPERTY(EditInstanceOnly, BlueprintReadWrite)
	AActor* train;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<AActor> wagonPrefab;

	UPROPERTY(EditInstanceOnly, BlueprintReadWrite)
	int wagonsCount;

	UPROPERTY(EditInstanceOnly, BlueprintReadWrite)
	float wagonsOffset;

	UPROPERTY(EditInstanceOnly, BlueprintReadWrite)
	float collisionSphereSize;

	UPROPERTY(EditInstanceOnly, BlueprintReadWrite)
	FVector initialForce;

	UPROPERTY(EditInstanceOnly, BlueprintReadWrite)
	bool enableDebugs;
};
