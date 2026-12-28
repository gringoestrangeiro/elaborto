# Créditos e origem do kstuff

Este diretório contém o código-fonte do `payloads/kstuff.elf` distribuído pelo ElAborto.

Ele é um merge de:

- **[EchoStretch/kstuff-ng](https://github.com/EchoStretch/kstuff-ng)** (v1.06) — base oficial do kstuff, patches de FPKG/FSELF, rest mode, patches do ShellCore e suporte 14.xx.
- **[Fenix46/kstuff-ng-14.xx](https://github.com/Fenix46/kstuff-ng-14.xx)** (ElKerninoStuff 0.1.5) — continuidade 14.xx com rest mode, FPKG debug nativo, geração de handles fake-key para mounts legacy PS4, performance do install alias-L2 14.23 e correções de limpeza de chaves.
- **[mja00/kstuff-ng](https://github.com/mja00/kstuff-ng)** (`feat/14.00-no-tf`) — patches de FPKG/FSELF no-TF, bypass de expiração launch-safe, npdrm no-TF, rest mode e suporte 14.23.
- **[Pharaoh2k/kstuff-ng-p2k](https://github.com/Pharaoh2k/kstuff-ng-p2k)** (`v1.06-p2k.2`) — otimizações seguras do instalador FPKG alias-L2 14.xx (polling dos replies A53/worker em vez do kevent atrasado, leituras de alias reduzidas) e correções de perfis/offsets 14.23, com contribuições de Zha0yuE e Mart/upstream.

Créditos aos autores e contribuidores dos projetos originais e patches:

- **sleirsgoevy** — kstuff original (ps4jb-payloads, branch `bd-jb`)
- **EchoStretch** — kstuff-ng e manutenção
- **Fenix46** — ElKerninoStuff / fork 14.xx
- **mja00** — feat/14.00-no-tf, rest mode, build 14.xx
- **pyro1992** — fixes de rest mode (apps/FPKG suspensos)
- **xEsurient** — reuso do patch residente no resume
- **Zha0yuE** — localização da `ppfs_cleanup_kthread_resume` / fix do worker de resume
- **eymenhuda** — performance do FPKG 14.23 e geração de handles legacy
- **xoalt** — correção de unmount fora do escopo do ShellCore
- **AsakuraFuuko**, **drakmor**, **Pharaoh2k**, **ArkSama**, **Fuuko**, **zecoxao**, **flatz**, **idlesauce**, **buzzer-re**, **Al-Azif** e demais contribuidores históricos do kstuff/kstuff-ng
- **BreadJS**, **Ascend**, **GK1899** — ElNino (base do ElAborto)
- **John Törnblom** — ps5-payload-elfldr e PS5 Payload SDK

Licença: **GPL-3.0** (veja `LICENSE`).
