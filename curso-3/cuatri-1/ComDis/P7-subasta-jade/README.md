# P7 — Subasta de libros con JADE

Sistema multiagente: un **vendedor** subasta libros (subasta inglesa, protocolo FIPA) y varios **compradores** pujan con un precio máximo privado por libro. Ontología `SubastasOntology` diseñada en Protégé (`protege/`) y codificada en SL.

- `src/Agentes/`: `Vendedor` y `Comprador` · `src/GUI/`: ventanas Swing · `src/ontologia/`: clases generadas
- `pruebas/`: escenarios de prueba (libros del vendedor y deseos de cada comprador)
- `DOCUMENTACION.md`: documentación completa (la `version_sin_gui` y `lib/jade.jar` que menciona no se incluyen)

```bash
javac -encoding UTF-8 -cp jade.jar -d out $(find src -name "*.java")
java -cp out:jade.jar jade.Boot -agents "vendedor:Agentes.Vendedor(pruebas/libros.txt);ana:Agentes.Comprador(pruebas/ana.txt)"
```
