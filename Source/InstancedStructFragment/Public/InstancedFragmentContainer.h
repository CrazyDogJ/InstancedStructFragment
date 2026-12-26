// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "StructUtils/InstancedStruct.h"
#include "InstancedFragmentContainer.generated.h"

USTRUCT(BlueprintType)
struct INSTANCEDSTRUCTFRAGMENT_API FInstancedFragmentContainer
{
	GENERATED_BODY()

public:
	// Instanced struct datas.
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	TArray<FInstancedStruct> DefaultFragments;

	// Return default item fragment.
	template <typename T>
		const T* GetFragmentPtr() const
	{
		const auto* Fragment = FindFragment(T::StaticStruct());
		return Fragment ? Fragment->template GetPtr<T>() : nullptr;
	}

	// Used in bp custom nodes.
	FInstancedStruct FindFragmentByClass(const UScriptStruct* StructType, bool& bValid) const;
	
#if WITH_EDITOR
	// Call it when this DefaultFragments of this struct changed.
	void RebuildTypeMapping();
#endif
	
protected:
	// 修复：蓝图可在运行时编辑数组，所有入口统一校验缓存索引和类型。
	const FInstancedStruct* FindFragment(const UScriptStruct* StructType) const;

	// Accelerate look up.
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere, AdvancedDisplay, Category = "Storage Info")
	TMap<const UScriptStruct*, int> TypeLookup;
};
