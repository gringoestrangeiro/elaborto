# ElAborto

PS5 WebKit jailbreak chain baseada no **[ElNino](https://github.com/BreadJS/elnino)**
de **BreadJS, Ascend & GK1899**, com autoload integrado de **kstuff** e
**Payload Manager**.

Firmwares: **14.00, 14.10, 14.20, 14.22 e 14.23**.

Ao abrir a página, a cadeia roda sozinha. Depois que o exploit carrega o
`elfldr.elf`, o servidor dele (porta `9021`) baixa e inicia automaticamente:

1. `payloads/kstuff.elf` — kstuff-ng 14.23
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

O PS5 precisa estar com internet para baixar os payloads do GitHub Pages.
Cada boot completo exige rodar a página novamente.

O autoload espera ~6 s depois de subir a porta 9021 para a cadeia do ElNino
terminar, carrega o kstuff e aguarda ~45 s (tempo do patch de FPKG/ShellUI)
antes de iniciar o Payload Manager, para eles não rodarem ao mesmo tempo.
O progresso fica em `/data/elaborto-autoload.log` no PS5.

## Estrutura

- `elfldr.elf` — ps5-payload-elfldr com autoload de `payloads/kstuff.elf` e `payloads/pldmgr.elf`
- `payloads/kstuff.elf` — kstuff-ng 14.23
- `payloads/pldmgr.elf` — Payload Manager v0.6.6
- `src/` — cadeia ElNino original (14.00–14.23)
- `tools/elfldr-autoload.patch` — patch do autoload aplicado ao ps5-payload-elfldr

## Créditos

- **BreadJS**, **Ascend** & **GK1899** — **[ElNino](https://github.com/BreadJS/elnino)** (base de toda a cadeia WebKit/14.xx)
- **John Törnblom** — ps5-payload-elfldr e PS5 Payload SDK
- **EchoStretch / comunidade** — kstuff-ng
- **itsPLK** — PS5 Payload Manager
- **SSN (Jaden Miller)** — userland R/W
- **n13ldo** — correções 14.00
