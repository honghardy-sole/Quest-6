// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VisualItem.generated.h"


DECLARE_LOG_CATEGORY_EXTERN(LogProject, Warning, All); // LogProject라는 이름의 로그 카테고리 선언

UCLASS()
class MYPROJECT_API AVisualItem : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AVisualItem();

	virtual void BeginPlay() override; // 가상함수 beginPlay 재정의

private:

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "ItemComponents")
	USceneComponent* SceneRoot; // SceneRoot라는 이름으로 Root Component 설정

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "ItemComponents")
	UStaticMeshComponent* StaticMeshComp; // StaticMeshComp 이름으로 Static Mesh Component 생성


	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ItemSetting")
	float RotationSpeed;

	float SpeedZ;

	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	virtual void Tick(float DeltaTime) override;

};
