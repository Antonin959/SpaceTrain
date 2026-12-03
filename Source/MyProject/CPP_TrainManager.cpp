// Fill out your copyright notice in the Description page of Project Settings.


#include "CPP_TrainManager.h"

AActor* UCPP_TrainManager::train = nullptr;
UPrimitiveComponent* UCPP_TrainManager::locomotive = nullptr;
USplineComponent* UCPP_TrainManager::spline = nullptr;

float UCPP_TrainManager::splineUpdateTimer = 0.0f;

void UCPP_TrainManager::MoveTrain(const TArray<AStaticMeshActor*>& planetsArray, FVector trainPos, float forceMultiplier)
{
	for (AStaticMeshActor* planet : planetsArray)
	{
		FVector planetPos = planet->GetActorLocation();
		float planetGravity = planet->GetActorScale().X * 100;

		FVector dir = planetPos - trainPos;
		float distance = dir.Length();

		float force = (9.81f * planetGravity) / (distance * distance);

		dir.Normalize();

		locomotive->AddImpulse(force * dir * forceMultiplier);
	}
}

void UCPP_TrainManager::RotateTrain()
{
	locomotive->SetWorldRotation(locomotive->GetPhysicsLinearVelocity().Rotation());
}

void UCPP_TrainManager::UpdateSpline(FVector trainPos)
{
	float deltaTime = locomotive->GetWorld()->GetDeltaSeconds();
	splineUpdateTimer += deltaTime;

	if (splineUpdateTimer >= 0.75f)
	{
		splineUpdateTimer = 0.0f;
		spline->AddSplinePoint(trainPos, ESplineCoordinateSpace::World);
	}

	int lastIndex = spline->GetNumberOfSplinePoints() - 1;
	if (lastIndex > 1)
		spline->SetLocationAtSplinePoint(lastIndex, trainPos, ESplineCoordinateSpace::World);

	GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red, FString::Printf(TEXT("a : %f"), splineUpdateTimer));
}

FVector UCPP_TrainManager::UpdateTrain(const TArray<AStaticMeshActor*> planetsArray, float forceMultiplier)
{
	if (!train || !locomotive || !spline)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red, TEXT("variables not initialized ! Initialize(train) need to be called !"));
		return FVector(0, 0, 0);
	}


	FVector trainPos = train->GetActorLocation();

	MoveTrain(planetsArray, trainPos, forceMultiplier);

	RotateTrain();

	UpdateSpline(trainPos);

	return planetsArray[0]->GetActorLocation();
}

void UCPP_TrainManager::Initialize(AActor* inTrain)
{
	train = inTrain;

	splineUpdateTimer = 0.0f;

	USceneComponent* trainSceneComponent = train->GetRootComponent();

	if (!trainSceneComponent)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red, TEXT("train root component cast failed"));
		return;
	}

	locomotive = Cast<UPrimitiveComponent>(trainSceneComponent);

	if (!locomotive)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red, TEXT("train primitive component cast failed"));
		return;
	}

	float childCount = trainSceneComponent->GetNumChildrenComponents();
	if (childCount < 1)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red, TEXT("train root invalid child count"));
		return;
	}

	spline = Cast<USplineComponent>(trainSceneComponent->GetChildComponent(0));

	if (!spline)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red, TEXT("train spline component cast failed"));
		return;
	}

	spline->DetachFromComponent(FDetachmentTransformRules::KeepWorldTransform);
}