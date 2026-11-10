// Fill out your copyright notice in the Description page of Project Settings.


#include "InstancedFragmentContainer.h"

FInstancedStruct FInstancedFragmentContainer::FindFragmentByClass(const UScriptStruct* StructType, bool& bValid) const
{
	const FInstancedStruct* Fragment = FindFragment(StructType);
	bValid = Fragment != nullptr;
	return Fragment ? *Fragment : FInstancedStruct();
}

const FInstancedStruct* FInstancedFragmentContainer::FindFragment(const UScriptStruct* StructType) const
{
	if (!StructType)
	{
		return nullptr;
	}

	// 修复：旧资产或经过蓝图修改的数组可能与类型缓存不同步。
	if (const int* Index = TypeLookup.Find(StructType))
	{
		if (DefaultFragments.IsValidIndex(*Index) && DefaultFragments[*Index].GetScriptStruct() == StructType)
		{
			return &DefaultFragments[*Index];
		}
	}
	// 与 RebuildTypeMapping 一致，同类型的最后一个条目优先。
	for (int32 Index = DefaultFragments.Num() - 1; Index >= 0; --Index)
	{
		if (DefaultFragments[Index].GetScriptStruct() == StructType)
		{
			return &DefaultFragments[Index];
		}
	}
	return nullptr;
}

#if WITH_EDITOR
void FInstancedFragmentContainer::RebuildTypeMapping()
{
	// Update lookup pre save.
	TypeLookup.Empty();
	
	for (int i = 0; i < DefaultFragments.Num(); i++)
	{
		if (DefaultFragments[i].IsValid())
		{
			auto Type = DefaultFragments[i].GetScriptStruct();
			TypeLookup.Add(Type, i);
		}
	}
}
#endif