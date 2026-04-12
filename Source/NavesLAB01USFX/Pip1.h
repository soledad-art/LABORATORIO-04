// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Pippo.h"
#include "Pip1.generated.h"

/**
 * 
 */
UCLASS()
class NAVESLAB01USFX_API APip1 : public APippo
{
	GENERATED_BODY()
public:
	APip1();

	// SOBRESCRITURA: Aplicando polimorfismo para perseguir
	virtual void AccionPrincipal(float DeltaTime) override;

private:
	float DistanciaDeteccion = 1500.0f;
};
