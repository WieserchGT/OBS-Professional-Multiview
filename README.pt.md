<div align="center">

# 🖥️ OBS Professional Multiview

<div align="center">

[![English](https://img.shields.io/badge/English-EN-2980b9?style=for-the-badge)](README.md)
[![Español](https://img.shields.io/badge/Espa%C3%B1ol-ES-c0392b?style=for-the-badge)](README.es.md)
[![Português](https://img.shields.io/badge/Portugu%C3%AAs-PT-27ae60?style=for-the-badge)](README.pt.md)

</div>

**Um multiview de transmissão para o OBS Studio: todas as cenas ao vivo, medidores de áudio e blocos de NO AR / REC / relógio / mixer na mesma grade.**
**Um multiview de transmissão para o OBS Studio: todas as cenas ao vivo, medidores de áudio e blocos de NO AR / REC / relógio / mixer na mesma grade.**

[![Compilação](https://github.com/WieserchGT/OBS-Professional-Multiview/actions/workflows/build.yml/badge.svg)](https://github.com/WieserchGT/OBS-Professional-Multiview/actions/workflows/build.yml)
[![Última versão](https://img.shields.io/github/v/release/WieserchGT/OBS-Professional-Multiview?sort=date)](https://github.com/WieserchGT/OBS-Professional-Multiview/releases/latest)
[![Downloads](https://img.shields.io/github/downloads/WieserchGT/OBS-Professional-Multiview/total)](https://github.com/WieserchGT/OBS-Professional-Multiview/releases)
[![Licença: GPL v2+](https://img.shields.io/badge/license-GPL--2.0--or--later-blue.svg)](LICENSE)

![OBS Studio](https://img.shields.io/badge/OBS%20Studio-32.1%2B-302E31?logo=obsstudio&logoColor=white)
![Plataformas](https://img.shields.io/badge/platforms-Windows%20%C2%B7%20macOS%20%C2%B7%20Linux-lightgrey)
![Testado](https://img.shields.io/badge/runtime%20tested-Windows%2011-informational)

[Português](#português)

<img src="docs/images/02-status8.png" alt="Multiview Pro com blocos NO AR, REC, relógio e mixer" width="860">

<img src="docs/images/01-scenes8.png" alt="Layout somente com cenas, aparência nativa" width="420">
<img src="docs/images/03-scenes24.png" alt="Layout com 24 cenas" width="420">

<img src="docs/images/05-settings.png" alt="Configurações" width="330">
<img src="docs/images/07-updates.png" alt="Atualizações e registro de alterações" width="330">

<sub>Conteúdo e valores de status de demonstração. Acima: 8 blocos + status. No meio: somente cenas (aparência nativa) e 24 cenas. Abaixo: configurações e atualizações.</sub>

</div>

---

## Português

**Conteúdo:** [Recursos](#recursos) · [Predefinições](#predefinições) · [Instalação](#instalação) · [Uso](#uso) · [Configurações e atualizações](#configurações-e-atualizações) · [Limitações](#limitações) · [Compilar a partir do código-fonte](#compilar-a-partir-do-código-fonte) · [Licença](#licença)

### Recursos

- **Aparência nativa**: os mesmos blocos, contornos, áreas seguras e nomes de cenas do multiview integrado; cada cena é desenhada a cada quadro.
- **Áudio**: medidores estéreo com escala em dB no programa e na prévia; medidores L/R finos em cada bloco de cena (a fonte de áudio mais alta da cena); um bloco de mixer com as fontes de áudio da cena do programa (e da cena de prévia no modo estúdio) e os dispositivos de áudio globais.
- **Blocos de status**: NO AR (tempo, bitrate, quadros perdidos, conexão, serviço), REC (tempo, arquivo, tamanho), relógio.
- **Edição no local**: clique, clique duplo, arraste para trocar, menu do botão direito, clique no nome de um bloco para escolher a cena.
- **Memoriza** a predefinição, as opções e a atribuição de blocos por janela e por coleção de cenas.
- **Leve**: nada é alocado por quadro no caminho de desenho; com os medidores desligados, não há processamento de áudio.
- **Idiomas**: espanhol (o idioma padrão, com fallback integrado) e inglês, seguindo o idioma do OBS.

### Predefinições

| Família | Cenas | Blocos |
| --- | --- | --- |
| Somente cenas | 4 · 8 · 16 · 24 · 32 | programa, prévia, cenas (8 e 24 idênticas ao multiview nativo) |
| Com status | 4 · 12 · 20 · 28 | programa, prévia, cenas, NO AR, REC, relógio, mixer |

<p align="center"><img src="docs/images/04-presets.png" alt="Seletor de predefinições" width="620"></p>

### Instalação

Baixe o arquivo zip do seu sistema em [Releases](https://github.com/WieserchGT/OBS-Professional-Multiview/releases/tag/v1.2.1) e extraia-o na pasta de plugins. Feche o OBS antes. Requer OBS Studio 32.1 ou mais recente (testado nas versões 32.2 e 33.0.0).

| Sistema operacional | Zip | Extrair em |
| --- | --- | --- |
| Windows, OBS 33 ou mais recente | `obs-multiview-pro-1.2.1-windows-x64-obs33.zip` | `C:\ProgramData\obs-studio\plugins\` |
| Windows, OBS 32.1 ou 32.2 | `obs-multiview-pro-1.2.1-windows-x64-obs32.zip` | `C:\ProgramData\obs-studio\plugins\` |
| macOS | `obs-multiview-pro-1.2.1-macos-universal.zip` | `~/Library/Application Support/obs-studio/plugins/` |
| Linux, Ubuntu 26.04, OBS 33 ou mais recente | `obs-multiview-pro-1.2.1-ubuntu-26.04-x86_64-obs33.zip` | `~/.local/share/obs-studio/plugins/` |
| Linux, Ubuntu 24.04, OBS 32.1 ou 32.2 | `obs-multiview-pro-1.2.1-ubuntu-24.04-x86_64.zip` | `~/.config/obs-studio/plugins/` |

Os arquivos incluem os arquivos de localização. Mantenha-os na pasta de dados do plugin: `obs-multiview-pro/data/locale/` no Windows e Linux, ou `obs-multiview-pro.plugin/Contents/Resources/locale/` no macOS. `en-US.ini` e `es-ES.ini` devem permanecer nessa pasta.

`SHA256SUMS.txt` lista as somas de verificação. Os binários não são assinados: no macOS, permita o plugin em *Ajustes do Sistema → Privacidade e Segurança* ou execute `xattr -dr com.apple.quarantine obs-multiview-pro.plugin`. Os zips do Linux são para Ubuntu com o PPA do OBS Studio (não Flatpak nem Snap); o OBS 33 é compatível apenas com Ubuntu 26.04 ou mais recente.

Os dois zips do Windows contêm o mesmo plugin e diferem apenas na estrutura de pastas: o OBS 33 lê `obs-multiview-pro\obs-multiview-pro.dll` e marca o layout antigo `bin\64bit` como *Legado*; o OBS 32 lê apenas `bin\64bit`. Instale um deles; ao passar do OBS 32 para o 33, exclua primeiro a pasta antiga `obs-multiview-pro` e extraia o zip do OBS 33. O zip do Ubuntu 26.04 é compilado para o OBS 33 (o PPA oferece apenas o OBS 33 nessa versão) e o OBS 32 não o aceita: no Linux, usuários do OBS 32 devem usar o zip do Ubuntu 24.04. A pasta Linux do novo layout vem do código-fonte do OBS 33, ainda não da documentação do OBS.

### Uso

Abra **Ferramentas → Multiview** (várias janelas são permitidas) e clique com o botão direito na janela.

| Ação | Resultado |
| --- | --- |
| Clicar em um bloco de cena | Modo estúdio: define a prévia. Caso contrário: define o programa |
| Clique duplo (modo estúdio) | Prévia e, em seguida, transição para o programa |
| Arrastar um bloco sobre outro | Troca as duas cenas |
| Botão direito | Layout, atribuir/remover cena, medidores, medidores nos blocos de cena, áreas seguras, sempre no topo, configurações |
| Clicar no nome de um bloco | Escolhe a cena para esse bloco |

Cenas com *Mostrar no Multiview* desativado são ignoradas, como no multiview nativo.

### Configurações e atualizações

**Ferramentas → Configurações do Multiview...** (ou botão direito → *Configurações...*):

- **Aparência**: cor da borda (a moldura sob os blocos), opacidade dos rótulos (50 % por padrão; 0 oculta os rótulos e o menu aberto ao clicar no nome), opacidade dos medidores (100 % por padrão), medidores de áudio nos blocos de cena (ativados por padrão, exibidos onde os medidores da janela estiverem ativados), janelas do multiview sempre no topo (desativado por padrão; a janela de configurações permanece acima delas). As alterações aparecem em tempo real em todas as janelas.
- **Atualizações**: *Verificar atualizações* agora ou automaticamente uma vez por dia (ativado por padrão, nunca durante transmissão ou gravação). Uma versão mais recente mostra o registro de alterações e *Abrir página de download*; *Ignorar esta versão* interrompe o lembrete. Uma verificação automática nunca abre uma janela: ela adiciona uma linha ao registro e uma opção *Atualização disponível* ao menu.
- **Privacidade**: cada verificação é uma solicitação HTTPS para `api.github.com`, enviando apenas a versão do plugin no User-Agent (o GitHub vê seu IP, como em qualquer conexão). Nada é baixado nem instalado. Para desativar, desmarque *Verificar atualizações automaticamente*. Detalhes em [SECURITY.md](SECURITY.md).

### Limitações

- Testado em tempo de execução somente no **Windows 11 com OBS 32.2 e 33.0.0** (Direct3D 11). As compilações para macOS e Linux compilam e passam nos testes unitários no CI, mas nunca foram executadas: relatos são bem-vindos.
- Linux com Wayland: o zip do Ubuntu 24.04 deixa a janela vazia (precisa do Qt 6.9, mas essa compilação usa o 6.4); inicie o OBS com `QT_QPA_PLATFORM=xcb`. O zip do Ubuntu 26.04 é compilado com Qt 6.10 e inclui o caminho do Wayland, que ainda não foi executado.
- Medidores: o programa acompanha a mixagem do programa (faixa 1); a prévia e os blocos de cena mostram a fonte de áudio mais alta da cena (pós-fader; as fontes de áudio listadas pelo mixer do OBS para uma cena, além das fontes de cenas aninhadas e grupos). Uma cena não tem áudio próprio: fontes que só são reproduzidas no ar (mídia configurada como *Reiniciar quando ativada*) permanecem silenciosas fora do ar. No máximo 128 fontes medidas por janela (mixer, prévia e, depois, blocos em ordem); as demais são registradas no log do OBS.
- Bloco de mixer: no máximo 7 fontes ao lado do PGM (primeiro os dispositivos globais, depois a cena do programa e, em seguida, a cena de prévia); as demais são omitidas e registradas no log do OBS.
- *CACHE* mostra o congestionamento da saída (o OBS não tem indicador de cache). Não há bloco de status do NDI.
- Cada janela do multiview aberta mede suas fontes por conta própria (um medidor de volume por fonte em cada janela); uma janela oculta ou minimizada não processa áudio.
- Com *sempre no topo*, as próprias janelas de diálogo do OBS (propriedades, configurações) podem abrir atrás do multiview, assim como acontece com os projetores do OBS mantidos no topo.

### Compilar a partir do código-fonte

```
cmake --preset windows-x64        # ou macos | ubuntu-x86_64
cmake --build --preset windows-x64
ctest --test-dir build_x64 -C RelWithDebInfo
```

O CMake baixa o OBS, suas dependências e o Qt no Windows e macOS. No Ubuntu, instale primeiro `libobs-dev`, `qt6-base-dev`, `qt6-base-private-dev` e `libcurl4-openssl-dev`. Mais informações em [docs/ci-notes.md](docs/ci-notes.md) e [docs/dev-environment-notes.md](docs/dev-environment-notes.md). Para adicionar um idioma, consulte [CONTRIBUTING.md](CONTRIBUTING.md).

### Licença

GPL-2.0-or-later, consulte [LICENSE](LICENSE).

[Problemas](https://github.com/WieserchGT/OBS-Professional-Multiview/issues) · [Segurança](SECURITY.md) · [Registro de alterações](CHANGELOG.md) · [Como contribuir](CONTRIBUTING.md)
