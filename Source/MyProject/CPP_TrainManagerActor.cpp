// Fill out your copyright notice in the Description page of Project Settings.


#include "CPP_TrainManagerActor.h"

// Sets default values
ACPP_TrainManagerActor::ACPP_TrainManagerActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ACPP_TrainManagerActor::BeginPlay()
{
	Super::BeginPlay();

	initializeCompleted = true;// Initialize();
	
}

// Called every frame
void ACPP_TrainManagerActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!initializeCompleted || isDead)
		return;

	UpdateTrain(DeltaTime);
}

void FTrainData::MoveTrain(const TArray<AStaticMeshActor*>& planetsArray, FVector trainPos, float forceMultiplier)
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

void FTrainData::RotateTrain()
{
	locomotive->SetWorldRotation(locomotive->GetPhysicsLinearVelocity().Rotation());
}

void ACPP_TrainManagerActor::UpdateSpline(const FVector trainPos, float deltaTime)
{
	//float deltaTime = locomotive->GetWorld()->GetDeltaSeconds();
	splineUpdateTimer += deltaTime;

	float speedTimeMultiplier = 1 / (locomotive->GetPhysicsLinearVelocity().Length() / 1000);

	if (splineUpdateTimer >= 0.25f * speedTimeMultiplier)
	{
		splineUpdateTimer = 0.0f;
		spline->AddSplinePoint(trainPos, ESplineCoordinateSpace::World);
	}

	int lastIndex = spline->GetNumberOfSplinePoints() - 1;
	if (lastIndex > 1)
		spline->SetLocationAtSplinePoint(lastIndex, trainPos, ESplineCoordinateSpace::World);

	spline->UpdateSpline();
}

void ACPP_TrainManagerActor::UpdateWagons(const FVector trainPos)
{
	int splineCount = spline->GetNumberOfSplinePoints();

	if (splineCount < 2 || wagonsCount <= 0)
		return;

	for (int wagonIndex = 0; wagonIndex < wagonsCount; wagonIndex++)
	{
		float splineDistance = spline->GetSplineLength() - wagonsOffset * (wagonIndex + 1);

		if (splineDistance < 0)
			continue;

		wagons[wagonIndex]->SetActorHiddenInGame(false);

		FVector alongSplinePosition = spline->GetLocationAtDistanceAlongSpline(splineDistance, ESplineCoordinateSpace::World);
		FRotator alongSplineRotation = spline->GetRotationAtDistanceAlongSpline(splineDistance, ESplineCoordinateSpace::World);

		wagons[wagonIndex]->SetActorLocation(alongSplinePosition);
		wagons[wagonIndex]->SetActorRotation(alongSplineRotation);
	}
}

void ACPP_TrainManagerActor::OnHit(const FVector trainPos)
{
	FHitResult hit;
	FCollisionQueryParams params;
	params.AddIgnoredActor(train);

	FVector collCenter = trainPos + train->GetActorForwardVector() * 100;

	TArray<FOverlapResult> Overlaps;
	bool hasHit = GetWorld()->OverlapMultiByChannel(Overlaps, collCenter, FQuat::Identity, ECC_Visibility, FCollisionShape::MakeSphere(collisionSphereSize), params);
	
	if (enableDebugs) DrawDebugSphere(GetWorld(), collCenter, collisionSphereSize, 8, hasHit ? FColor::Green : FColor::Red, false, 0.05f);


	if (hasHit)
	{
		for (const FOverlapResult& Overlap : Overlaps)
		{
			if (AActor* hitActor = Overlap.GetActor())
			{		
				if (hitActor->ActorHasTag(FName("Planet")))
				{
					if (enableDebugs) GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, FString::Printf(TEXT("train hit: %s"), *hitActor->GetClass()->GetName()));

					DestroyTrain();
				}
			}
		}
	}

}

void ACPP_TrainManagerActor::DestroyTrain()
{
	train->Destroy();
	for (AActor* wagon : wagons)
		wagon->Destroy();
	isDead = true;
}

void ACPP_TrainManagerActor::UpdateTrain(float deltaTime)
{
	for (FTrainData& trainData : trainDatas)
	{
		FVector trainPos = trainData.train->GetActorLocation();

		trainData.MoveTrain(planetsArray, trainPos, forceMultiplier);

		trainData.RotateTrain();
	}


	/*FVector trainPos = train->GetActorLocation();

	MoveTrain(trainPos);

	RotateTrain();

	UpdateSpline(trainPos, deltaTime);

	UpdateWagons(trainPos);

	OnHit(trainPos);*/
}

bool ACPP_TrainManagerActor::Initialize()
{
	isDead = false;
	splineUpdateTimer = 0.0f;

	USceneComponent* trainSceneComponent = train->GetRootComponent();

	if (!trainSceneComponent)
	{
		GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, TEXT("train root component cast failed"));
		return false;
	}

	locomotive = Cast<UPrimitiveComponent>(trainSceneComponent);

	if (!locomotive)
	{
		GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, TEXT("train primitive component cast failed"));
		return false;
	}

	float childCount = trainSceneComponent->GetNumChildrenComponents();
	if (childCount < 1)
	{
		GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, TEXT("train root invalid child count"));
		return false;
	}

	spline = Cast<USplineComponent>(trainSceneComponent->GetChildComponent(0)->GetChildComponent(0));

	if (!spline)
	{
		GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, TEXT("train spline component cast failed"));
		return false;
	}

	spline->DetachFromComponent(FDetachmentTransformRules::KeepWorldTransform);

	if (!wagonPrefab)
	{
		GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, TEXT("wagon prefab class not set"));
		return false;
	}

	wagons.SetNum(wagonsCount);
	for (int index = 0; index < wagonsCount; index++)
	{
		wagons[index] = GetWorld()->SpawnActor<AActor>(wagonPrefab, train->GetActorLocation(), FRotator(0, 0, 0));
		wagons[index]->SetActorHiddenInGame(true);
	}


	locomotive->AddImpulse(initialForce * forceMultiplier);
	return true;
}

void ACPP_TrainManagerActor::CreateTrain()
{
	UWorld* world = GetWorld();

	AActor* newTrain = world->SpawnActor<AActor>(train->GetClass(), FVector(0, 0, 0), FRotator(0, 0, 0));

	FTrainData newTrainData;

	if (!newTrainData.Initialize(world, newTrain, 3, wagonPrefab))
	{
		GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, TEXT("new train not added : initialize not successful"));
		return;
	}

	trainDatas.Add(newTrainData);
}
bool FTrainData::Initialize(UWorld* world, AActor* inTrain, int wagonsCount, const TSubclassOf<AActor> wagonPrefab)
{
	train = inTrain;

	USceneComponent* trainSceneComponent = train->GetRootComponent();

	if (!trainSceneComponent)
	{
		GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, TEXT("train root component cast failed"));
		return false;
	}

	locomotive = Cast<UPrimitiveComponent>(trainSceneComponent);

	if (!locomotive)
	{
		GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, TEXT("train primitive component cast failed"));
		return false;
	}

	float childCount = trainSceneComponent->GetNumChildrenComponents();
	if (childCount < 1)
	{
		GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, TEXT("train root invalid child count"));
		return false;
	}

	spline = Cast<USplineComponent>(trainSceneComponent->GetChildComponent(0)->GetChildComponent(0));

	if (!spline)
	{
		GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, TEXT("train spline component cast failed"));
		return false;
	}

	spline->DetachFromComponent(FDetachmentTransformRules::KeepWorldTransform);

	if (!wagonPrefab)
	{
		GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, TEXT("wagon prefab class not set"));
		return false;
	}

	wagons.SetNum(wagonsCount);
	for (int index = 0; index < wagonsCount; index++)
	{
		wagons[index] = world->SpawnActor<AActor>(wagonPrefab, train->GetActorLocation(), FRotator(0, 0, 0));
		wagons[index]->SetActorHiddenInGame(true);
	}

	GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, TEXT("IT IS WORKING"));
	return true;
}