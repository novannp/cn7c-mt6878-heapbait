#!/usr/bin/env python3
"""Resolve Nuxt __NUXT_DATA__ indices for Camon 50 family models."""
import json
from pathlib import Path

CATALOG = Path(__file__).resolve().parent / "camon50_tecno_catalog.json"


def deref(pool, obj):
    if isinstance(obj, int):
        if 0 <= obj < len(pool):
            return deref(pool, pool[obj])
        return obj
    if isinstance(obj, list):
        if len(obj) == 2 and isinstance(obj[0], str) and obj[0] in (
            "Reactive",
            "ShallowReactive",
            "Set",
        ):
            return deref(pool, obj[1])
        return [deref(pool, x) for x in obj]
    if isinstance(obj, dict):
        return {k: deref(pool, v) for k, v in obj.items()}
    return obj


def main():
    pool = json.loads(CATALOG.read_text(encoding="utf-8"))
    pinia = deref(pool, pool[19] if len(pool) > 19 else None)
    if not isinstance(pinia, dict):
        print("pinia missing")
        return
    model_store = pinia.get("model", {})
    models = model_store.get("models", [])
    if not isinstance(models, list):
        print("models missing", type(models))
        return
    print(f"Models in SSR payload: {len(models)}\n")
    for m in models:
        if not isinstance(m, dict):
            continue
        title = m.get("title")
        mid = m.get("id")
        mod = m.get("module") or {}
        brand = m.get("brand") or {}
        feats = m.get("features") or []
        print("=" * 60)
        print(f"title: {title}")
        print(f"id:    {mid}")
        print(f"brand: {brand.get('title') if isinstance(brand, dict) else brand}")
        if isinstance(mod, dict):
            print(f"module title: {mod.get('title')}")
            print(f"module icon:  {str(mod.get('icon', ''))[:80]}...")
        print(f"features ({len(feats)}):", ", ".join(feats[:8]), "..." if len(feats) > 8 else "")


if __name__ == "__main__":
    main()