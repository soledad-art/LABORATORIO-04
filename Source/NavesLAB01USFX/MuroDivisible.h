// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Muro.h"
#include "MuroDivisible.generated.h"

/**
 * 
 */
UCLASS()
class NAVESLAB01USFX_API AMuroDivisible : public AMuro
{
	GENERATED_BODY()

public:
	AMuroDivisible();

	// POLIMORFISMO: Genera nuevas secciones al reaccionar
	virtual void Reaccionar() override;

private:
	// ENCAPSULACIÓN: Control interno para no dividirse infinitamente
	bool bSeHaDividido;

	UPROPERTY(EditAnywhere, Category = "Division")
	float DistanciaSeparacion;
};