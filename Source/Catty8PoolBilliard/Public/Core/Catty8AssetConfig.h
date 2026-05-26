// Copyright Catty8 Pool Billiard.
//
// Catty8AssetConfig.h
// Central content-path registry. All ConstructorHelpers::FObjectFinder calls
// in the project read from this header so paths only need to be fixed in one
// place when the Content Browser layout changes.
//
// Paths verified against on-disk .uasset files after Albert's 2026-05-26
// import pass (multi-pack Fab.com integration).

#pragma once

#include "CoreMinimal.h"

namespace Catty8AssetPaths
{
	// ==== Billiard hardware ===================================================
	// 8ball.glb landed as Ball.uasset + Text.uasset under .../8ball/StaticMeshes
	static const TCHAR* BilliardBall      = TEXT("/Game/ImportedAssets/Billiard/8ball/StaticMeshes/Ball.Ball");
	static const TCHAR* BilliardBallText  = TEXT("/Game/ImportedAssets/Billiard/8ball/StaticMeshes/Text.Text");
	static const TCHAR* BilliardBallMatBlack = TEXT("/Game/ImportedAssets/Billiard/8ball/Materials/Black.Black");
	static const TCHAR* BilliardBallMatWhite = TEXT("/Game/ImportedAssets/Billiard/8ball/Materials/White.White");

	// billard_table.glb came in as 5 sub-meshes, one per material slot.
	// We expose the "main felt" piece for the decorative overlay and let
	// BilliardTable.cpp pull the others as additional StaticMeshComponents.
	static const TCHAR* TablePiece_141 = TEXT("/Game/ImportedAssets/Billiard/billard_table/StaticMeshes/Billard_Material__141_0.Billard_Material__141_0");
	static const TCHAR* TablePiece_142 = TEXT("/Game/ImportedAssets/Billiard/billard_table/StaticMeshes/Billard_Material__142_0.Billard_Material__142_0");
	static const TCHAR* TablePiece_39  = TEXT("/Game/ImportedAssets/Billiard/billard_table/StaticMeshes/Billard_Material__39_0.Billard_Material__39_0");
	static const TCHAR* TablePiece_40  = TEXT("/Game/ImportedAssets/Billiard/billard_table/StaticMeshes/Billard_Material__40_0.Billard_Material__40_0");

	// Alias kept for code that just wants "give me one table mesh".
	static const TCHAR* BilliardTable = TEXT("/Game/ImportedAssets/Billiard/billard_table/StaticMeshes/Billard_Material__141_0.Billard_Material__141_0");

	// cc0_cue_stick.glb — single mesh, clean import.
	static const TCHAR* CueStick     = TEXT("/Game/ImportedAssets/Billiard/cc0_cue_stick/StaticMeshes/cc0_cue_stick.cc0_cue_stick");
	static const TCHAR* CueStickMat  = TEXT("/Game/ImportedAssets/Billiard/cc0_cue_stick/Materials/CueStick.CueStick");

	// ==== Cats ================================================================
	// Main cat — has full PBR (base/normal/roughness/metallic) and eye materials.
	static const TCHAR* CatDefault    = TEXT("/Game/ImportedAssets/Cats/cat/StaticMeshes/cat.cat");
	static const TCHAR* CatLowPoly    = TEXT("/Game/ImportedAssets/Cats/low_poly_cat/StaticMeshes/low_poly_cat.low_poly_cat");

	// cat_character_pack — 45 cat variants under geometry_0..geometry_44.
	// Used by CatPawn to randomise visual per spawn so the lobby isn't
	// full of identical cats.
	static const TCHAR* CatPackFolder = TEXT("/Game/ImportedAssets/Cats/cat_character_pack/StaticMeshes/");
	static constexpr int32 CatPackCount = 45;

	// ==== Bar environment (NEW — multi-pack) ==================================
	// 66 modular pieces — walls, floor, ceiling, counter, shelves. Indexed
	// geometry_0..geometry_65, content varies by index. BarRoom.cpp picks
	// a curated subset; the rest are available for set-dressing later.
	static const TCHAR* BarEnvFolder      = TEXT("/Game/ImportedAssets/UI/bar_environment_modular/StaticMeshes/");
	static constexpr int32 BarEnvCount    = 66;

	// 36 stools + chairs. Place around bar counter + lobby walls.
	static const TCHAR* BarFurnitureFolder = TEXT("/Game/ImportedAssets/UI/bar_furniture_stools_chairs/StaticMeshes/");
	static constexpr int32 BarFurnitureCount = 36;

	// 30 bottles + glasses. Scatter behind bar counter.
	static const TCHAR* BarPropsFolder    = TEXT("/Game/ImportedAssets/UI/bar_props_bottles_glasses/StaticMeshes/");
	static constexpr int32 BarPropsCount  = 30;

	// 18 neon signs — wall decoration, contributes to ambient light.
	static const TCHAR* NeonSignFolder    = TEXT("/Game/ImportedAssets/UI/neon_signs_pack/StaticMeshes/");
	static constexpr int32 NeonSignCount  = 18;

	// ==== Fallback chain ======================================================
	static const TCHAR* FallbackSphere   = TEXT("/Engine/BasicShapes/Sphere.Sphere");
	static const TCHAR* FallbackCube     = TEXT("/Engine/BasicShapes/Cube.Cube");
	static const TCHAR* FallbackCylinder = TEXT("/Engine/BasicShapes/Cylinder.Cylinder");

	// ==== Helpers =============================================================
	// Build a path to geometry_N.geometry_N inside a Fab-style pack folder.
	// Example: BuildGeometryPath(CatPackFolder, 7) -> "...cat_character_pack/StaticMeshes/geometry_7.geometry_7"
	inline FString BuildGeometryPath(const TCHAR* FolderPath, int32 Index)
	{
		return FString::Printf(TEXT("%sgeometry_%d.geometry_%d"), FolderPath, Index, Index);
	}
}
