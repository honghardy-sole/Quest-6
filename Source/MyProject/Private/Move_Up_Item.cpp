// Fill out your copyright notice in the Description page of Project Settings.


#include "Move_Up_Item.h"

DEFINE_LOG_CATEGORY(LogProject_up); // LogProject라는 이름의 로그 카테고리 정의

// Sets default values
AMove_Up_Item::AMove_Up_Item()
{
	// 변수 ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

	PrimaryActorTick.bCanEverTick = true; // Tick함수 설정을 위한 함수

	RotationSpeed = 90.0f;
	SpeedZ = 200.0f;
	MaxRange = 1000.0f;  // 최대 이동 범위 기본값 설정
	DirectionZ = 1.0f;   // 초기 방향은 위로 설정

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
	if (MaterialAsset.Succeeded())
	{
		StaticMeshComp->SetMaterial(0, MaterialAsset.Object); // StaticMeshComp의 0번째 Material을 MaterialAsset에서 로드한 오브젝트로 설정
	}
	// 컴포넌트 설정 ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------
}

// 함수 ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

void AMove_Up_Item::BeginPlay()
{
	Super::BeginPlay();
	UE_LOG(LogProject_up, Warning, TEXT("Item Show Up!"));

}

void AMove_Up_Item::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	UE_LOG(LogProject_up, Warning, TEXT("%s EndPlay!"), *GetName()); // GetName() 함수는 AActor 클래스에서 상속된 함수로, 현재 액터의 이름을 반환

	Super::EndPlay(EndPlayReason);
}

void AMove_Up_Item::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	FVector NewLocation = GetActorLocation(); // 현재 액터의 월드 위치를 가져온다

	// 왕복 이동 계산: (속도 * 방향 * 시간)을 현재 위치에 더함
	NewLocation.Z += (SpeedZ * DirectionZ) * DeltaTime;

	// 상한선 및 하한선 체크하여 방향 전환
	if (NewLocation.Z >= MaxRange)
	{
		NewLocation.Z = MaxRange; // 범위 이탈 방지를 위한 고정
		DirectionZ = -1.0f;       // 아래로 방향 전환
	}
	else if (NewLocation.Z <= 0.0f)
	{
		NewLocation.Z = 0.0f;     // 범위 이탈 방지를 위한 고정
		DirectionZ = 1.0f;        // 위로 방향 전환
	}

	SetActorLocation(NewLocation); 	// 계산된 새로운 위치를 액터에 적용한다

	// RotationSpeed가 0이 아니라면 회전/ 이동 처리
	if (!FMath::IsNearlyZero(RotationSpeed))
	{
		// 초당 RotationSpeed만큼, 한 프레임당 (RotationSpeed * DeltaTime)만큼 회전
		AddActorLocalRotation(FRotator(0.0f, RotationSpeed * DeltaTime, 0.0f));
	}
}

// 함수 ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------