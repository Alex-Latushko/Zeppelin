// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

#include "Level/EntityOnMap.h"

#include "TilesManagers/TerrainType.h"

#include "BaseUnit.generated.h"

class UPointLightComponent;

class UUnitMovementComponent;
class UTransportComponent;
class ABaseTile;
class UUnitActionsList;
class UUnitAction;
class UUnitStatusWidget;
class UWidgetComponent;

/**
 * 
 */
UCLASS()
class ZEPPELIN_API ABaseUnit : public AEntityOnMap
{
	GENERATED_BODY()

public:
	ABaseUnit();

	virtual void OnSelected() override;
	virtual void OnDeselected() override;
	virtual void SetCurrentTile(ABaseTile* tile) override;
	virtual void OnTurnStarted();

	void CleanMovePath();
	void AddTileToMove(ABaseTile* tile);
	int GetMovementForTerrain(ETerrainType terrainType) const;

	bool IsPawnMoving() const;

	int32 GetActionPoints() const;
	int32 GetMaxActionPoints() const;
	bool HasActionPoints(int32 value = 1);
	void RestoreActionPoints();
	void ResetAllActionPoints();
	void SpendActionPoints(int32 pointsToSpend);

	FText GetUnitName() const;
	const TArray<UUnitAction*>& GetUnitActions() const;

	void SetCurrentTransport(ABaseUnit* transportUnit);
	UTransportComponent* GetTransportComponent();
	bool HasTransportComponent();

	void UpdateStatusWidget();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	void SetCurrentActionPoints(int32 value);
	void InitActions();
	void InitStatusWidget();

protected:
	UPROPERTY(EditAnywhere)
	UPointLightComponent* pointLightComponent;

	UPROPERTY(EditAnywhere)
	UUnitMovementComponent* mUnitMovementComponent;

	UPROPERTY(EditAnywhere)
	int32 mBaseMaxActionPoints;

	UPROPERTY(VisibleAnywhere)
	int32 mCurrentActionPoints;

	UPROPERTY(EditDefaultsOnly)
	FText mName;

	UPROPERTY(EditDefaultsOnly)
	UUnitActionsList* mActionList;

	UPROPERTY()
	TArray<UUnitAction*> mActions;

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf< UUnitStatusWidget> mUnitStatusWidgetClass;
	UPROPERTY()
	UWidgetComponent* mUnitStatusWidgetComponent;
	UPROPERTY()
	UUnitStatusWidget* mUnitStatusWidget;

	ABaseUnit* mCurrentTransport;
};
