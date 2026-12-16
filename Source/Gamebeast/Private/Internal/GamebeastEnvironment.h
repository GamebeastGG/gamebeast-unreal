// Copyright (c) Gamebeast Inc. All Rights Reserved. Licensed under the Gamebeast Community License; see LICENSE.

#pragma once

#include "CoreMinimal.h"
#include "GamebeastTypes.h"

/**
 * Environment aliases, normalized the way the backend does (`toAliasSlug` in
 * @gamebeast/sdk-contract, plus the `studio` synonym).
 *
 * One setting: an alias (production, development, or a project's custom environment such as
 * `staging`), or empty for automatic. Every route takes it in the `environment` header; on the v1
 * routes it wins over `isstudio` (sdk-contract 1.4.0), which is still sent for older backends.
 */
namespace Gamebeast::Environment
{
	inline const FString Production = TEXT("production");
	inline const FString Development = TEXT("development");

	/** Lowercase, whitespace to `-`, strip non `[a-z0-9-]`, collapse and trim dashes. */
	FString ToAliasSlug(const FString& Value);

	/**
	 * The alias the SDK sends. Empty (or whitespace) is automatic: development when bIsEditor, else
	 * production. `studio` is development. Any other value is slugged and passed through as a
	 * custom environment, unless nothing is left of it (e.g. "!!!"): then bOutUnsupported is set and
	 * the automatic alias is returned.
	 */
	FString Resolve(const FString& Environment, bool bIsEditor, bool& bOutUnsupported);

	/**
	 * `isstudio` for the v1 routes, read only by a backend older than sdk-contract 1.4.0 (a current
	 * one uses `environment`): production is false, anything else true.
	 */
	bool ToLegacyIsStudio(const FString& Alias);
}
