#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "NavesLAB01USFXGameMode.generated.h"

// Forward Declarations para mejorar tiempos de compilación
class AEnemigo;
class APawn; class APippo;
class AMuro; 

UCLASS(MinimalAPI)
class ANavesLAB01USFXGameMode : public AGameModeBase
{ 
	GENERATED_BODY()

public:
	ANavesLAB01USFXGameMode();

protected:
	// Ciclo de vida principal
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	void AlternarEstadosNaves();

	float CronometroCiclo; 
	bool bEstaEnFormacion;

public:
	/** CONTENEDORES (Arrays) */

	// Registro de naves enemigas normales
	UPROPERTY()
	TArray<AEnemigo*> AEnemigos;

	// Registro de muros (Bloques y Trampas)
	UPROPERTY()
	TArray<AMuro*> AMuros;

	// Registro de la jerarquía Pippo (POLIMORFISMO)
	UPROPERTY()
	TArray<APippo*> MisEntidadesPippo;

	/** GESTIÓN DE FORMACIÓN */
	FTimerHandle TimerFormacion;
	void FormarNavesFrentePawn();

	UPROPERTY()
	APawn* PlayerPawn;
	UPROPERTY(EditAnywhere, Category = "Configuracion")
	float IntervaloFormacion = 5.0f;

	UPROPERTY(EditAnywhere, Category = "Configuracion")
	float EspaciadoVertical = 120.0f; // Un poco más de espacio para las 20 naves
};
