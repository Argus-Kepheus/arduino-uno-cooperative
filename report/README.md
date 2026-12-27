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

O relatório atual não depende de nenhuma figura externa. A pasta `figures/`
guarda `front-cover.png`, a captura do circuito no Wokwi usada no
[`README.md`](../README.md) da raiz.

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
