// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Pippo.generated.h"

UCLASS()
class NAVESLAB01USFX_API APippo : public AActor
{
	GENERATED_BODY()

public:
	// Establece los valores por defecto
	APippo();

protected:
	// Llamado cuando el juego comienza o al spawnear
	virtual void BeginPlay() override;

public:
	// Llamado en cada frame
	virtual void Tick(float DeltaTime) override;

	/** * MÉTODO VIRTUAL: Comportamiento principal de la entidad.
	 * Se marca como virtual para que Pip1 y Pip2 puedan sobrescribirlo (Polimorfismo).
	 */
	virtual void AccionPrincipal(float DeltaTime);

protected:
	/** ENCAPSULACIÓN: Componentes y atributos protegidos */

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Pippo|Componentes")
	UStaticMeshComponent* MallaPippo;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pippo|Atributos")
	float VelocidadBase;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pippo|Atributos")
	FString NombreEntidad;

public:
	/** GETTERS (Encapsulación): Para acceder a datos protegidos desde fuera si es necesario */
	FORCEINLINE FString GetNombreEntidad() const { return NombreEntidad; }
	FORCEINLINE void SetVelocidadBase(float NuevaVel) { VelocidadBase = NuevaVel; }
};