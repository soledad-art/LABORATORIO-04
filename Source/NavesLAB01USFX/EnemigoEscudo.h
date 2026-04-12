// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EnemigoEspecializado.h"
#include "EnemigoEscudo.generated.h"

/**
 * 
 */
UCLASS()
class NAVESLAB01USFX_API AEnemigoEscudo : public AEnemigoEspecializado
{
	GENERATED_BODY()

public:
	AEnemigoEscudo();

protected:
	virtual void Mover(float DeltaTime) override;

	float RadioOrbita = 150.0f;
};