# LIGHTHOUSE KEEPER

เกม PS2 low poly 3D เกี่ยวกับผู้ดูแลประภาคาร ใช้เอนจิน [Tyra](https://github.com/h4570/tyra) ดูแผนใน [PLAN.md](PLAN.md)

## เล่น
ดาวน์โหลด artifact `lighthouse-keeper` จาก GitHub Actions แล้วเปิด `lighthouse.elf` ใน PCSX2

D-pad หรือคันซ้าย: ซ้าย/ขวา หมุนกล้อง, ขึ้น/ลง ซูม

## Build เอง
ต้องมี Linux x86-64, ps2dev v2.0.0 และไลบรารี 32 บิต (ดู `.github/workflows/build.yml`)

```
./tools/setup-tyra.sh
export PATH="$PWD/vclpp:$PATH"
make engine
make
```
