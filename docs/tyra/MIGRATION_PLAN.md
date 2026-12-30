# LIGHTHOUSE-KEEPER — Tyra Hybrid Migration

สถานะ: Phase 1 planning checkpoint  
วันที่: 30 ธันวาคม 2026

## เป้าหมาย

ทดลองย้าย LIGHTHOUSE-KEEPER จาก C + PS2SDK/gsKit ไปใช้ Tyra Engine (C++) โดยไม่ทำลายต้นฉบับ M0 และไม่เปลี่ยน build ที่ใช้งานได้บน `main`.

แนวทางนี้เป็น Hybrid Migration: เก็บฉากเดิมไว้เป็น baseline/reference และสร้าง Tyra prototype แยกใน branch นี้

## Baseline ที่ตรวจพบ

- Default branch: `main`
- Baseline commit: `61d547f159045fd0ecccdf0fb7a73c465304f5d6`
- Existing source: `src/main.c` (C + gsKit)
- Existing output: `lighthouse.elf`
- Existing CI: `.github/workflows/build.yml`
- M0 currently draws a night scene with 2D primitives; it is not yet a navigable 3D island.
- Existing GitHub Actions run #1 succeeded and uploaded `lighthouse-keeper-elf`.

## Tyra reference pin

- Upstream: https://github.com/h4570/tyra
- Reference release: `v2.7.3`
- Tag commit: `1e396fb1a319f5f11832a4e05813cd895e0eb336`
- Official hello tutorial uses C++ (`.cpp`), includes `engine.hpp`, constructs `Tyra::Engine`, and calls `engine.run(&game)`.
- Official tutorial Makefile uses the Tyra tutorial base Makefile and links the Tyra engine.

The release pin is a source reference only. A reproducible container/toolchain lock has not yet been verified.

## Migration rules

1. Do not modify or delete `src/main.c` in this experiment.
2. Do not change the production `Makefile` or current build workflow in Phase 1.
3. Do not overwrite `lighthouse.elf` with a Tyra build.
4. Put all Tyra-specific source and build files under a separate directory, initially `tyra/`.
5. Use a distinct output name such as `lighthouse_tyra_smoke.elf`.
6. Do not copy Tyra engine source or VCLPP dependency into this repository until dependency licenses and notices are confirmed.
7. Do not claim emulator compatibility until the produced ELF is actually tested in PCSX2.

## Phase plan

### Phase 1.1 — Baseline and architecture (this checkpoint)

- Record the original source/build baseline.
- Pin the Tyra source reference.
- Define isolation rules and output naming.
- No source or workflow changes.

### Phase 1.2 — Toolchain reproducibility audit

Before adding a build job, verify:
- Tyra container image tag and immutable digest.
- PS2DEV and VCLPP dependency revisions used by the selected Tyra release.
- Compiler/tool versions inside the container.
- Required assets and build commands.
- License texts and third-party notices.

Do not rely on mutable `latest` tags or moving dependency branches for a reproducible build.

### Phase 1.3 — Isolated Tyra hello smoke test

- Add a minimal C++ Tyra program under `tyra/`.
- Add a separate build target/workflow job.
- Build to `lighthouse_tyra_smoke.elf`.
- Keep the original C/gsKit build running independently.
- Upload both artifacts with unambiguous names.

### Phase 1.4 — First 3D lighthouse scene

After the smoke test builds and boots:
- Create a low-poly island blockout.
- Add a lighthouse tower and lamp room.
- Add a controllable camera and basic DualShock 2 movement.
- Keep the first scene small and measure frame time before adding effects.

### Phase 1.5 — Visual systems

- Sky gradient and day/night color transitions.
- Ocean surface and restrained wave animation.
- Lighthouse beam rotation and visibility.
- Fog and weather only after the base scene is stable.

## Acceptance criteria

Phase 1 is complete only when:
- The original build remains unchanged and succeeds.
- The Tyra toolchain is pinned and documented.
- A separate Tyra ELF is produced by CI.
- The artifact is tested in PCSX2; actual boot/render status is recorded.
- No claim is made that the full gameplay migration is complete.

## Current status

| Item | Status |
|---|---|
| Baseline inspected | Complete |
| Experimental branch created | Complete |
| Tyra release source pin recorded | Complete |
| Reproducible toolchain lock | Pending |
| Tyra C++ smoke-test source | Pending |
| Tyra CI build | Pending |
| PCSX2 test | Pending |
