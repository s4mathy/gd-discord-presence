# gd-discord-presence

Muestra en tu perfil de Discord el nivel de Geometry Dash que estás jugando, tu progreso y un icono de dificultad.
Para **Geometry Dash 2.2081 y 2.2091** en **Android** y **Windows**, con las mismas funciones.

> El soporte para 2.2091 compila, pero todavía no está probado dentro del juego.

## Descargas

| Archivo | Dónde | Para qué |
|---|---|---|
| `gd-discord-presence-2.2081.geode` | [Última release](https://github.com/s4mathy/gd-discord-presence/releases/latest) | El mod para GD 2.2081, con Geode 5 (Android y Windows) |
| `gd-discord-presence-2.2091.geode` | [Última release](https://github.com/s4mathy/gd-discord-presence/releases/latest) | El mod para GD 2.2091, con Geode 6.1.0 o posterior (Android y Windows) |
| `app-auxiliar.apk` | [Última release](https://github.com/s4mathy/gd-discord-presence/releases/latest) | App auxiliar (solo Android) |

> Usa el `app-auxiliar.apk` de la v1.1.9 o posterior. El de releases anteriores no tiene auto deafen.

## Activar en el celular (Android)

### La primera vez

1. Instala [Geode](https://geode-sdk.org) y ten la app de Discord con tu sesión iniciada.
2. Instala `app-auxiliar.apk`. Si tenías la app auxiliar antigua, desinstálala antes.
3. Abre Geometry Dash desde Geode, entra en Geode y usa **Install from file** con el `.geode` de tu versión de GD. Reinicia el juego.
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

1. Mira si tu Geometry Dash es la versión **2.2081** o **2.2091**.
2. Instala [Geode](https://geode-sdk.org) para Windows.
3. Entra en Geode dentro del juego, usa **Install from file** con el `.geode` de tu versión de GD y reinicia.
4. Abre Discord **de escritorio** (la web no sirve), permite compartir tu actividad y luego abre el juego.

En PC no necesitas el APK ni ninguna app auxiliar.

## Todo lo que hace el mod

### Qué sale en tu perfil

La actividad se llama **Geometry Dash** e incluye el tiempo transcurrido desde que se conectó.

| Dónde estás | Primera línea | Segunda línea |
|---|---|---|
| Menús | `Menu principal` | `Browsing Menus` |
| Editor | Nombre del nivel | `In Editor (1500 objects)` |
| Nivel | `Nombre del nivel (ID)` | Tu progreso (tabla siguiente) |
| Nivel sin ID (propio, sin subir) | `Nombre del nivel - Playtesting` | Tu progreso |

No se muestra el creador del nivel. En el editor, la cantidad de objetos se actualiza cada 30 segundos.

### Progreso según el modo

| Modo | Segunda línea |
|---|---|
| Normal | `Actual: 52% \| Best 0%: 80%` |
| Normal, nivel ya pasado | `Actual: 52% \| Best 0%: GG!` |
| StartPos | `StartPos: 60% -> 74% \| Best StartPos: 91%` |
| Práctica | `Practica: 35% -> 52% \| Best CheckP: 61%` |
| Práctica con StartPos | `CheckP+SP: 60% -> 74% \| Best C+SP: 91%` |
| Plataforma | `Modo plataforma` |

- `35% -> 52%` significa: el intento empezó en 35% y va por 52%.
- **Best 0%** es tu récord empezando desde el principio.
- **Best StartPos / CheckP / C+SP** es lo más lejos que llegaste desde ese mismo punto de inicio. Cada punto lleva el suyo y se reinicia al salir del nivel.

### Icono de dificultad

Debajo del icono del juego aparece la cara de dificultad del nivel; su nombre se ve al tocarla o pasar el cursor por encima:
Auto, Easy, Normal, Hard, Harder, Insane, Demon, Easy Demon, Medium Demon, Hard Demon, Insane Demon, Extreme Demon o Unrated.

### Contador de intentos
El contador va pegado al Best 0%: `Best 0%: 62% x2` son las veces que perdiste justo en ese porcentaje. Al pasarte el nivel sale `Best 0%: GG! x5`, las veces que lo completaste.

- Los conteos se guardan por nivel y por porcentaje, y no se borran al cerrar el juego.
- Solo cuentan los intentos desde 0%, sin noclip, speedhack ni TPS bypass.
- Si tu Best es anterior al mod, el contador aparece cuando vuelvas a llegar a ese porcentaje.

### Noclip

La primera vez que algo te habría matado y sigues vivo, el mod pasa a modo noclip hasta que se reinicie el intento:

| Modo | Segunda línea |
|---|---|
| Normal | `Noclip run: 52% \| Deaths: 3` |
| Práctica o StartPos | `Noclip run: 35% -> 52% \| Deaths: 3` |
| Plataforma | `Noclip run \| Deaths: 3` |

- **Deaths** cuenta los choques que te habrían matado en ese intento.
- El noclip no actualiza ningún Best del mod. En un nivel donde usaste noclip, el mod guarda su propio Best 0% limpio.
- El récord guardado **por el juego** no se modifica. Para protegerlo, activa el Safe Mode de tu menú de hacks.
- Todavía no está confirmado dentro del juego con cada menú de hacks (Mega Hack, QOLMod, Eclipse, GDH).

### Speedhack

El mod no busca ningún menú en concreto: compara el tiempo del juego con el reloj real, así que detecta velocidades menores y mayores que x1.

| Modo | Segunda línea |
|---|---|
| Normal | `Speedhack run 0.73x: 52%` |
| Práctica o StartPos | `Speedhack run 2.67x: 35% -> 52%` |
| Plataforma | `Speedhack run 1.28x` |
| Con noclip a la vez | `Speedhack: 2.67x \| Deaths: 3` |

- La velocidad se muestra con hasta dos decimales.
- Tarda alrededor de **1,5 segundos** en confirmarlo. Un uso más breve que eso puede no detectarse.
- El intento queda marcado hasta que se reinicie y **no actualiza ningún Best** del mod. El récord guardado por el juego no se modifica.
- Para no dar falsas alarmas se ignoran las pausas, las cargas y los tirones, y de **0.85x a 1.15x** (incluidos) no se marca; se marca desde **0.84x hacia abajo** y desde **1.16x hacia arriba**.
- Las funciones que frenan el juego de otra forma (frame stepper, lock delta) pueden marcarse o no, según cómo lo hagan.
- Probado con simulaciones; todavía no confirmado dentro del juego.

### TPS / physics bypass

El juego normal hace 240 pasos de física por segundo. Si hace más (desde unos 245), el mod lo marca. Por debajo de 240 no se marca nada.

| Caso | Segunda línea |
|---|---|
| Normal | `TPS bypass 360: 52%` |
| Práctica o StartPos | `TPS bypass 480: 35% -> 52%` |
| Plataforma | `TPS bypass 360` |
| Con noclip | `TPS bypass 360 \| Deaths: 3` |
| Con speedhack | `Speedhack 2x + TPS 360: 52%` |

- Tarda alrededor de 1,5 segundos en confirmarlo.
- El intento no actualiza ningún Best del mod.
- Se mide lo que el juego hace de verdad: con algunos mod menus el número puede no coincidir exactamente con el que escribiste.
- Probado con simulaciones; todavía no confirmado dentro del juego.

### Botón en el menú de pausa

En la columna de botones de la derecha aparece un botón circular con el icono de Discord:

| Opción | Qué hace |
|---|---|
| Mandar estados a Discord (activada) | Si la desactivas, el mod no manda nada a Discord |
| Mostrar longitud del nivel en vez de ID | Muestra `Nombre (0:35 / 1:20)`: lo que llevas y la duración del nivel. En plataforma, solo el tiempo |
| No presionar | Mejor no |

Las dos opciones se guardan. En Android, al desactivar los estados la app auxiliar se detiene: para volver a activarlos, además de marcar la opción, abre la app y pulsa **Start Presence**.

### Auto deafen
En la pausa, dentro del botón de Discord, activa **Auto deafen** y elige el porcentaje. Se ensordece al llegar a ese % y vuelve el audio al morir, pasarte el nivel o salir.

**Windows** (todavía sin probar): en Discord de escritorio, **Ajustes → Atajos de teclado**, añade **Activar/desactivar ensordecer** con `Ctrl+Shift+F9`. El atajo es un interruptor: si ya estás ensordecido a mano, apaga el auto deafen. La tecla se puede cambiar con **Tecla de ensordecer**; **Default de Discord** pone `Ctrl+Shift+D`, que también conviene añadir en los atajos de Discord para que funcione con el juego en primer plano. Con la tecla no funciona Discord web.

**Llamada en otra PC (Discord web, todavía sin probar):** en la pausa → botón de Discord → **Llamada en PC**, actívala. En la PC, descomprime `extension-chrome.zip`, abre `chrome://extensions`, activa el **Modo de desarrollador**, usa **Cargar descomprimida**, escribe el código del juego en la extensión y recarga Discord. La señal pasa por [ntfy.sh](https://ntfy.sh) (servicio de terceros con límites de uso). Quien tenga tu código puede ensordecerte: no lo compartas. Discord no permite modificar su cliente, así que úsala bajo tu riesgo.

**Llamada en la app de Discord de otra PC (todavía sin probar):** en **Llamada en PC** cambia a **App de PC** y elige la tecla (siempre con `Ctrl+Shift`). En la PC descomprime `receptor-pc.zip`, abre **Abrir receptor.bat**, escribe el código y deja la ventana abierta. Pon la misma tecla en los atajos de Discord.

**Android:** la app auxiliar pulsa **Ensordecer** en la notificación de llamada.

- En la app auxiliar pulsa **Activar auto deafen** y dale acceso a notificaciones. Si sale en gris: Ajustes → Aplicaciones → GD Discord RPC → ⋮ → Permitir ajustes restringidos.
- Solo funciona en intentos desde 0%. No en práctica, StartPos ni plataforma.
- Viene desactivado.

### Cada cuánto se actualiza

- Al jugar, el mod revisa el progreso cada **1 segundo**.
- En Windows envía a Discord como máximo una vez cada 4 segundos.
- Discord puede tardar un poco más en mostrar el cambio.
- Si la app auxiliar (Android) o Discord (Windows) aún no están listos, el mod los vuelve a buscar cada 3 segundos en el menú principal.

### Avisos y versiones

- Una vez por sesión, al llegar al menú, comprueba si hay una release más nueva. Si la hay, muestra el aviso **Nueva version** con **Luego** o **Descargar**. No se instala solo.
- Geode muestra la versión actual del mod y los cambios de cada versión.

### Ajustes dentro de Geode

| Ajuste | Qué hace |
|---|---|
| Menu status | Cambia el texto de los menús |
| Editor status | Cambia el texto del editor; `{objects}` se sustituye por la cantidad de objetos |
| Level status | Ya no tiene efecto |
| Helper app → Show install prompt | Android: ofrece instalar la app auxiliar. PC: solo avisa de que no hace falta |

### Para tener en cuenta

- En la vista pequeña del perfil, Discord puede cortar las líneas largas con "…". Al abrir el perfil se ven completas.
- En Android, la actividad puede tardar un poco en desaparecer después de cerrar el juego. En Windows se borra al cerrarlo.

## Si algo falla

- **No aparece nada (Android):** revisa el registro de la app auxiliar. Si ves `RPC connection closed`, repite el paso 4 de la primera vez, abre Discord y pulsa **Stop presence** y **Start Presence**.
- **No aparece nada (Windows):** cierra el juego, abre Discord de escritorio y vuelve a entrar.
- **Geode ofrece actualizar "Discord RPC Mobile":** no aceptes, podrías perder estos cambios.

## Actualizaciones

Desde la v1.0.15, el juego avisa al llegar al menú si hay una release más nueva. **Descargar** abre la página; instala el nuevo `.geode` de tu versión de GD con **Install from file**.
Los cambios de cada versión están en [changelog.md](changelog.md) y dentro de Geode.

## Compilar

**Actions → Compilar mod → Run workflow.** Compila las dos versiones de GD con el mismo código y publica una release nueva (desmarca **Publicar la release** para solo compilar). La versión y las novedades salen de la primera entrada de `changelog.md`, así que cada release necesita una entrada nueva. Antes, añade su entrada en `changelog.md`.

## Créditos y licencia

Adaptación de [Discord RPC Mobile](https://github.com/MalikHw/Dihcord), de MalikHw47 (GPL-3.0).
Los iconos de dificultad se cargan desde [GDBrowser](https://github.com/jozsefsallai/GDBrowser).
