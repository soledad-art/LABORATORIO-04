// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Muro.h"
#include "MuroFasma.generated.h"

/**
 * 
 */
UCLASS()
class NAVESLAB01USFX_API AMuroFasma : public AMuro
{
	GENERATED_BODY()

public:
	AMuroFasma();

	// POLIMORFISMO: Sobrescribimos la reacción
	virtual void Reaccionar() override;

protected:
	virtual void BeginPlay() override;

private:
	// Función encargada de cambiar el estado físico y visual
	void AlternarFase();

	FTimerHandle TimerFase;
	bool bEsTangible;

	UPROPERTY(EditAnywhere, Category = "Fasma")
	float TiempoDeFase;
};