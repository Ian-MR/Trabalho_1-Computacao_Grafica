# Guia rápido – Compilação com Makefile (OpenGL/GLUT)

Este projeto usa um **Makefile** para simplificar a compilação e execução dos códigos em **C com OpenGL/GLUT**.

## Comandos principais

### Compilar todos (sem executar)

```bash
make build
```

### Compilar e executar um programa específico

Exemplo com `hello_glut.c`:

```bash
make hello_glut
```

Exemplo com `2024-basicGlMousePolygonTransform.c`:

```bash
make 2024-basicGlMousePolygonTransform
```

### Limpar todos os executáveis

```bash
make clean
```

---

## Estrutura dos arquivos

* **SOURCES**: lista de arquivos `.c`
* **bin/**: pasta onde ficam os executáveis
* **TARGETS**: nomes dos executáveis (iguais aos arquivos, mas sem `.c`)

---

## Exemplo prático

Se você tem `hello_glut.c`:

```bash
make hello_glut
```

Isso vai:

1. Compilar `hello_glut.c` → gerar `bin/hello_glut`
2. Executar automaticamente o programa