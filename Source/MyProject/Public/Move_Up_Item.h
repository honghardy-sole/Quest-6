// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Move_Up_Item.generated.h"


DECLARE_LOG_CATEGORY_EXTERN(LogProject_up, Warning, All); // LogProject라는 이름의 로그 카테고리 선언

UCLASS()
class MYPROJECT_API AMove_Up_Item : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AMove_Up_Item();

	virtual void BeginPlay() override; // 가상함수 beginPlay 재정의



private:

protected:
	USceneComponent* SceneRoot; // SceneRoot라는 이름으로 Root Component 설정

	UStaticMeshComponent* StaticMeshComp; // StaticMeshComp 이름으로 Static Mesh Component 생성

	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	virtual void Tick(float DeltaTime) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ItemSetting")
	float RotationSpeed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ItemSetting")
	float SpeedZ;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ItemSetting")
	float MaxRange;


	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ItemSetting")
	float DirectionZ; // 현재 이동 방향 (1.0: 상승, -1.0: 하강)

};
