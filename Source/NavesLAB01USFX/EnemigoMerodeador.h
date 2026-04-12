// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EnemigoEspecializado.h"
#include "EnemigoMerodeador.generated.h"

/**
 * 
 */
UCLASS()
class NAVESLAB01USFX_API AEnemigoMerodeador : public AEnemigoEspecializado
{
	GENERATED_BODY()

public:
	AEnemigoMerodeador();

	// Parámetros del zigzag
	float AmplitudEsquive = 400.0f;
	float FrecuenciaEsquive = 5.0f;

protected:
	// Sobrescribimos el movimiento para aplicar el patrón de superficie
	virtual void Mover(float DeltaTime) override;
};
