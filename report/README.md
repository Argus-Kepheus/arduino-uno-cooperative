# Relatório LaTeX

Esta pasta contém o relatório técnico da arquitetura-base do projeto
`arduino-uno-cooperative`.

## Estrutura

```text
report/
├── relatorio.tex
├── relatorio.pdf
├── build.ps1
├── README.md
└── figures/
    ├── README.md
    └── front-cover.png
```

O relatório usa `figures/front-cover.png`, a captura do circuito no Wokwi, que
também aparece no [`README.md`](../README.md) da raiz.

A revisão atual é a 2, de 27 de dezembro de 2026. O relatório é um retrato do
projeto na data da capa; a documentação atualizada continuamente fica em
[`docs/`](../docs/README.md). Ao publicar uma nova revisão, atualize a data, o
histórico de revisões e o PDF no mesmo commit.

## Compilação no PowerShell

A partir da pasta `report/`:

```powershell
.\build.ps1
```

O script tenta `latexmk -lualatex` e, se necessário, usa duas passagens de
`lualatex`.

Opções:

```powershell
.\build.ps1 -Clean
.\build.ps1 -KeepTemp
.\build.ps1 -Open
```

## TeXstudio

Abra `relatorio.tex`, selecione **LuaLaTeX** como compilador e compile duas
vezes. O arquivo já contém `% !TeX program = lualatex`.
