# ElAborto

PS5 WebKit jailbreak chain baseada no **[ElNino](https://github.com/BreadJS/elnino)**
de **BreadJS, Ascend & GK1899**, com autoload integrado de **kstuff** e
**Payload Manager**.

Firmwares: **14.00, 14.10, 14.20, 14.22 e 14.23**.

Ao abrir a página, a cadeia roda sozinha. Depois que o exploit carrega o
`elfldr.elf`, o servidor dele (porta `9021`) baixa e inicia automaticamente:

1. `payloads/kstuff.elf` — kstuff-ng 1.06 + patches do ElKerninoStuff (14.23, jogos PS4 fPKG e rest mode)
2. `payloads/pldmgr.elf` — Payload Manager v0.6.6 (web em `http://PS5_IP:8084`)

## Como usar

1. No PS5, vá em **Configurações → Rede → Configurar conexão à Internet**,
   edite sua conexão e coloque o **DNS Primário** `45.56.67.85` (DNS Secundário vazio).
2. Abra o **Guia do Usuário** pelas Configurações e, no navegador, acesse:
   **`https://gringoestrangeiro.github.io/elaborto/`**
3. Acompanhe os logs na tela. Quando terminar, o PS5 mostra as notificações de
   carregamento do `kstuff.elf` e do Payload Manager.
4. O Payload Manager sobe em `http://IP_DO_PS5:8084` e instala o atalho
   **Payload Manager** na home (aba Mídia).

O autoload espera ~6 s depois de subir a porta 9021 para a cadeia do ElNino
terminar, carrega o kstuff e aguarda ~45 s (tempo do patch de FPKG/ShellUI)
antes de iniciar o Payload Manager, para eles não rodarem ao mesmo tempo.
O progresso fica em `/data/elaborto-autoload.log` no PS5.

## Modo offline (cache local no PS5)

Depois de carregar esta versão uma vez com o servidor/DNS local (ou internet) e
esperar a notificação **“ElAborto offline ready”**:

1. o PS5 guarda o site e o `elfldr.elf` no cache offline do WebKit (`cache.appcache`);
2. o payload `payloads/elaborto-setup.elf` grava `kstuff.elf` e `pldmgr.elf` em
   `/data/elaborto/` e instala o app **ElAborto** na tela inicial;
3. nos próximos boots, abra o app **ElAborto** na home: ele carrega o site do
   cache local, executa o JB e carrega kstuff/pldmgr do armazenamento do PS5,
   sem precisar de internet nem do DNS local ligado.

O primeiro carregamento ainda precisa do servidor local/DNS ou internet para
popular o cache e rodar o setup. Log do setup: `/data/elaborto-setup.log`.

## Estrutura

- `elfldr.elf` — ps5-payload-elfldr com autoload de kstuff/pldmgr (local em `/data/elaborto/` com fallback HTTP)
- `payloads/kstuff.elf` — kstuff-ng 1.06 + patches do ElKerninoStuff (14.23, PS4 fPKG, rest mode)
- `payloads/pldmgr.elf` — Payload Manager v0.6.6
- `payloads/elaborto-setup.elf` — instala o app ElAborto na home e grava os payloads locais para uso offline
- `cache.appcache` — manifesto de cache offline do site (AppCache)
- `offline-setup/` — código-fonte do payload de setup offline (GPL-3.0)
- `kstuff-src/` — código-fonte do kstuff modificado (GPL-3.0; veja `kstuff-src/CREDITS.md`)
- `src/` — cadeia ElNino original (14.00–14.23)
- `tools/elfldr-autoload.patch` — patch original do autoload aplicado ao ps5-payload-elfldr

## Créditos

- **BreadJS**, **Ascend** & **GK1899** — **[ElNino](https://github.com/BreadJS/elnino)** (base de toda a cadeia WebKit/14.xx)
- **John Törnblom** — ps5-payload-elfldr, PS5 Payload SDK e app installer original (ftpsrv)
- **itsPLK** — Payload Manager (app launcher/AppCache offline e base do app installer do ElAborto)
- **EchoStretch / comunidade** — **[kstuff-ng](https://github.com/EchoStretch/kstuff-ng)** (base oficial 1.06)
- **Fenix46 / comunidade** — **[ElKerninoStuff / kstuff-ng-14.xx](https://github.com/Fenix46/kstuff-ng-14.xx)** (patches 14.xx, rest mode, FPKG debug nativo, handles PS4, perf 14.23)
- **mja00** — patches no-TF, rest mode e suporte 14.23 do kstuff-ng
- **Pharaoh2k** — **[kstuff-ng-p2k](https://github.com/Pharaoh2k/kstuff-ng-p2k)** (polling do instalador FPKG alias-L2 14.xx, leituras de alias reduzidas e correções de offset/perfil 14.23)
- **Pyro1992**, **Zha0yuE**, **xEsurient**, **eymenhuda**, **xoalt** e demais contribuidores do kstuff — correções de rest mode, resume worker, FPKG/PS4 e performance
- **sleirsgoevy** — kstuff original
- **itsPLK** — PS5 Payload Manager
- **SSN (Jaden Miller)** — userland R/W
- **n13ldo** — correções 14.00

O código-fonte do kstuff modificado está em `kstuff-src/` (licença GPL-3.0; créditos completos em `kstuff-src/CREDITS.md`).
