// Fill out your copyright notice in the Description page of Project Settings.


#include "Move_Righjt_Item.h"

DEFINE_LOG_CATEGORY(LogProject_right); // LogProject라는 이름의 로그 카테고리 정의

// Sets default values
AMove_Righjt_Item::AMove_Righjt_Item()
{
	// 변수 ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

	PrimaryActorTick.bCanEverTick = true; // Tick함수 설정을 위한 함수
	MoveSpeed = 200.0f;
	MaxRange = 2000.0f;
	DirectionX = 1.0f;   // 초기 방향은 위로 설정

	// 변수 ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

	// 컴포넌트 설정 ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// Scene Component를 생성하고 SceneRoot로 설정
	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	SetRootComponent(SceneRoot); // SceneRoot를 Root Component로 설정


	// Static Mesh Component를 생성하고 Scene Component에 Attach
	StaticMeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	StaticMeshComp->SetupAttachment(SceneRoot);


	//Script/Engine.StaticMesh'/Game/Resources/Shapes/Shape_WideCapsule.Shape_WideCapsule'
	//Script/Engine.MaterialInstanceConstant'/Game/Resources/Materials/M_Gem_D.M_Gem_D'
	
	static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("StaticMesh'/Game/Resources/Shapes/Shape_WideCapsule.Shape_WideCapsule'")); // MeshAsset 변수에 대해 UStaticMesh 타입의 오브젝트를 찾아 static으로 할당하여 선언
	if (MeshAsset.Succeeded()) // MeshAsset이 성공적으로 로드되었는지 확인 Succeeded() 함수 사용
	{
		StaticMeshComp->SetStaticMesh(MeshAsset.Object); // StaticMeshComp의 Static Mesh를 MeshAsset에서 로드한 오브젝트로 설정
	}

	static ConstructorHelpers::FObjectFinder<UMaterial> MaterialAsset(TEXT("Material'/Game/Resources/Materials/M_Gem_D.M_Gem_D'")); // MaterialAsset 변수에 대해 UMaterial 타입의 오브젝트를 찾아 static으로 할당하여 선언
	if(MaterialAsset.Succeeded())
	{
		StaticMeshComp->SetMaterial(0, MaterialAsset.Object); // StaticMeshComp의 0번째 Material을 MaterialAsset에서 로드한 오브젝트로 설정
	}
	// 컴포넌트 설정 ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------
}

// 함수 ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

void AMove_Righjt_Item::BeginPlay()
{
	Super::BeginPlay();
	StartLocation = GetActorLocation();

	UE_LOG(LogProject_right, Warning, TEXT("Right Moving Item Show Up at: %s"), *StartLocation.ToString());
	
}

void AMove_Righjt_Item:: EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	UE_LOG(LogProject_right, Warning, TEXT("%s EndPlay!"), *GetName()); // GetName() 함수는 AActor 클래스에서 상속된 함수로, 현재 액터의 이름을 반환
	
	Super::EndPlay(EndPlayReason);
}

void AMove_Righjt_Item::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	FVector NewLocation = GetActorLocation();

	// 이동 계산
	NewLocation.X += (MoveSpeed * DirectionX) * DeltaTime;

	// 기준을 '0'이 아니라 'StartLocation.X'로 잡습니다.
	float MinRange = StartLocation.X;
	float MaxRangeValueX = StartLocation.X + MaxRange;

	if (NewLocation.X >= MaxRangeValueX)
	{
		NewLocation.X = MaxRangeValueX;
		DirectionX = -1.0f;
	}
	else if (NewLocation.X <= MinRange)
	{
		NewLocation.X = MinRange;
		DirectionX = 1.0f;
	}

	SetActorLocation(NewLocation);
}

// 함수 ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

