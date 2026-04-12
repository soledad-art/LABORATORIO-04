// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Muro.h"
#include "MuroBloque.generated.h"

/**
 * 
 */
UCLASS()
class NAVESLAB01USFX_API AMuroBloque : public AMuro
{
	GENERATED_BODY()

public:
    AMuroBloque();

    // POLIMORFISMO
    virtual void Reaccionar() override;
};