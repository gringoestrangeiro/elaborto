# offline-setup

Payload (`payloads/elaborto-setup.elf`) que prepara o ElAborto para funcionar sem internet após o primeiro carregamento:

- grava cópias locais de `kstuff.elf` e `pldmgr.elf` em `/data/elaborto/`;
- instala o app lançador **ElAborto** (`ELAB00001`) na home do PS5, apontando para `https://manuals.playstation.net/elaborto/?probe=1`.

O `elfldr.elf` modificado usa os payloads em `/data/elaborto/` quando existem, e só busca pela rede como fallback. O site usa `cache.appcache` (AppCache do WebKit) para abrir offline, do mesmo jeito que o app do Payload Manager.

Baseado no `app_installer.c` do [Payload Manager](https://github.com/itsPLK/ps5-payload-manager) (GPL-3.0), cuja implementação original veio do ftpsrv de John Törnblom.

Build:

```sh
make PS5_PAYLOAD_SDK=/caminho/do/ps5-payload-sdk
```
