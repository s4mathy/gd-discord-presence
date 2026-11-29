# gd-discord-presence

Muestra en tu perfil de Discord el nivel de Geometry Dash que estás jugando, tu progreso y un icono de dificultad.
Para **Geometry Dash 2.2081** en **Android** y **Windows**.

## Descargas

| Archivo | Dónde | Para qué |
|---|---|---|
| `gd-discord-presence.geode` | [Última release](https://github.com/s4mathy/gd-discord-presence/releases/latest) | El mod (Android y Windows) |
| `app-auxiliar.apk` | [Última release](https://github.com/s4mathy/gd-discord-presence/releases/latest) | App auxiliar (solo Android) |

> Usa el `app-auxiliar.apk` de la v1.0.15 o posterior. El de releases anteriores es una versión antigua.

## Activar en el celular (Android)

### La primera vez

1. Instala [Geode](https://geode-sdk.org) y ten la app de Discord con tu sesión iniciada.
2. Instala `app-auxiliar.apk`. Si tenías la app auxiliar antigua, desinstálala antes.
3. Abre Geometry Dash desde Geode, entra en Geode y usa **Install from file** con el `.geode`. Reinicia el juego.
4. En **Ajustes → Aplicaciones**, para **Discord** y para **GD Discord RPC**:
   - Quita las restricciones de batería.
   - En Xiaomi, Redmi o POCO, activa además **Inicio automático**.
5. En los ajustes de privacidad de actividad de Discord, permite compartir tu actividad.

### Cada vez que juegues

1. Abre **Discord** y déjalo en segundo plano.
2. Abre **GD Discord RPC** y pulsa **Start Presence**. Acepta los permisos si los pide.
3. Abre Geometry Dash desde Geode.

Para apagarlo, vuelve a la app y pulsa **Stop presence**.

## Activar en la PC (Windows)

> La versión de Windows compila, pero todavía no está probada.

1. Comprueba que tu Geometry Dash sea la versión **2.2081**.
2. Instala [Geode](https://geode-sdk.org) para Windows.
3. Entra en Geode dentro del juego, usa **Install from file** con el `.geode` y reinicia.
4. Abre Discord **de escritorio** (la web no sirve), permite compartir tu actividad y luego abre el juego.

En PC no necesitas el APK ni ninguna app auxiliar.

## Qué se muestra

Primera línea: `Nombre del nivel (ID)`

| Modo | Segunda línea |
|---|---|
| Normal | `Actual: 52% \| Best 0%: 80%` |
| StartPos | `StartPos: 60% -> 74% \| Best StartPos: 91%` |
| Práctica | `Practica: 35% -> 52% \| Best CheckP: 61%` |
| Plataforma | `Modo plataforma` |
| Noclip | `Noclip run: 52% \| Deaths: 3` |

Si ya pasaste el nivel desde 0%, en modo normal se muestra `Best 0%: GG!`.
El Best de StartPos o checkpoint se reinicia al salir del nivel.
El noclip se detecta la primera vez que algo te habria matado. Ese intento no actualiza los Best que muestra el mod; el record guardado por el juego no se modifica.
En la vista pequeña del perfil, Discord puede cortar las líneas largas con "…".

## Si algo falla

- **No aparece nada (Android):** revisa el registro de la app auxiliar. Si ves `RPC connection closed`, repite el paso 4 de la primera vez, abre Discord y pulsa **Stop presence** y **Start Presence**.
- **No aparece nada (Windows):** cierra el juego, abre Discord de escritorio y vuelve a entrar.
- **Geode ofrece actualizar "Discord RPC Mobile":** no aceptes, podrías perder estos cambios.

## Actualizaciones

Desde la v1.0.15, el juego avisa al llegar al menú si hay una release más nueva. **Descargar** abre la página; instala el nuevo `.geode` con **Install from file**.
Los cambios de cada versión están en [changelog.md](changelog.md) y dentro de Geode.

## Compilar

**Actions → Compilar mod → Run workflow.** Publica una release nueva. Antes, añade su entrada en `changelog.md`.

## Créditos y licencia

Adaptación de [Discord RPC Mobile](https://github.com/MalikHw/Dihcord), de MalikHw47 (GPL-3.0).
Los iconos de dificultad se cargan desde [GDBrowser](https://github.com/jozsefsallai/GDBrowser).
