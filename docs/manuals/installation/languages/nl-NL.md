# Slimmemetermodule

De slimmemetermodule leest elke 5 minuten de standen van uw elektriciteitsmeter en gasmeter uit via de P1-poort van uw slimme meter, en stuurt ze naar de onderzoeksserver. Het scherm toont steeds hoeveel stroom u op dat moment gebruikt.

Heeft u al een ander apparaat in de P1-poort, zoals een energiemonitor of een kastje van uw energieleverancier? Dat blijft werken: het krijgt dezelfde gegevens via de module (stap 3).

# Wat zit er in de doos?

<!-- box_contents -->

Afhankelijk van uw meetcampagne kan er ook bij zitten:

<!-- box_options -->

Mist er iets? Neem contact op met de organisatie van uw meetcampagne; de contactgegevens staan onder **Info** in de NeedForHeat-app.

# Installatie

## 1. Zet de module in elkaar

Zitten de onderdelen al aan elkaar, ga dan naar stap 2. Anders:

1. Klik het aansluitblok (P1-BASE) op de achterkant van de module met scherm. Het past maar op één manier: de pijl op het aansluitblok wijst naar de bovenkant van het scherm. Druk het recht en stevig aan.
2. Heeft u een batterijhouder (BatteryBASE) gekregen? Klik die dan op dezelfde manier achter op het aansluitblok. De batterijen zitten er al in.

![Aansluitblok met de pijl naar boven](../assets/assembled-back.jpg)

_De achterkant van het aansluitblok: de pijl wijst naar boven._

![Aansluitblok vlak voor het vastklikken](../assets/assemble.jpg)

_Vlak voor het vastklikken: de pootjes en pennetjes van het aansluitblok passen in de achterkant van de module met scherm._

![Module en aansluitblok aan elkaar](../assets/assembled.jpg)

_Goed vastgeklikt: het aansluitblok sluit rondom aan._

Het aansluitblok heeft twee aansluitingen: de **bovenste** is voor de kabel naar de slimme meter, de **onderste** voor een ander apparaat dat u misschien al op de meter had.

![De onderste aansluiting, voor een ander apparaat](../assets/lower-socket.jpg)

_De onderkant: onderaan de aansluiting voor een ander apparaat, daarboven de USB-C-aansluiting van de module._

## 2. Zoek de P1-poort van uw slimme meter

![P1-poort op een slimme meter](../assets/P1MeterEnexis.png)

_Waar de P1-poort zit, verschilt per slimme elektriciteitsmeter: bovenaan, in het midden of onderaan, soms achter een klepje. Het is een klein, vierkant gaatje, zoals voor een telefoonstekker._

![P1-poort met het klepje open](../assets/p1-port-kaifa.jpg)

_Een ander voorbeeld (Kaifa MA304), met het klepje open._

## 3. Sluit de module aan

1. Zit er al een kabel van een ander apparaat in de P1-poort? Haal die eruit (druk op het lipje) en steek hem in de **onderste** aansluiting van de module.
2. Steek de korte kabel uit de doos in de **bovenste** aansluiting van de module en in de P1-poort van de meter. U voelt een klik.
3. Laat de module aan de kabel hangen, of leg hem in de buurt neer.

![Korte kabel in de bovenste aansluiting](../assets/cable-top-socket.jpg)

_De korte kabel in de bovenste aansluiting: de kant waar de bovenkant van het scherm zit._

![Module aan de slimme meter](../assets/module-in-meter.jpg)

_Zo hangt de module aan de meter: de korte kabel in de bovenste aansluiting, en in de onderste de kabel van een ander apparaat, als u dat heeft._

![Groen lampje naast de bovenste aansluiting](../assets/cable-in-meter.jpg)

_De kabel in de P1-poort van de meter; het groene lampje knippert als de meter gegevens stuurt._

Naast elke aansluiting zit een groen lampje. Het knippert als er gegevens over die kabel gaan: het bovenste als de meter gegevens stuurt, het onderste als uw andere apparaat gegevens krijgt. Heeft u een ander apparaat aangesloten, dan knipperen ze meestal de hele tijd: elke seconde, of bij oudere meters elke 10 seconden. Zonder ander apparaat knippert alleen het bovenste lampje, en alleen als de module meet: om de 5 of 15 minuten.

## 4. Zet de module aan

De module wordt uitgeschakeld geleverd. Het scherm toont dan **Info? Scan!**, met onderaan **Uit** en **Zet aan**: een e-inkscherm houdt het beeld vast zonder stroom. Die QR-code scant u met de camera van uw telefoon; hij leidt naar deze handleiding en de app.

![Module die uit staat, nog niet gekoppeld](../assets/device-off.jpg)

_De module staat uit en is nog niet gekoppeld._

Druk kort op de **aan-knop aan de zijkant** (niet op het wieltje). Het scherm ververst en toont een andere QR-code, de koppelcode, met onderaan **Scan met app** en **Aan**.

![Module die aan staat en wacht op de app](../assets/device-on.jpg)

_De module staat aan en wacht op de app. Op uw scherm staat in het midden de koppelcode; die is hier onleesbaar gemaakt._

Zo ziet u op het scherm of de module uit of aan staat:

- **Uit** en **Zet aan**: de module is uit en doet niets. De QR-code (**Info? Scan!**) is voor de camera van uw telefoon.
- **Scan met app** en **Aan**: de module is aan en wacht op de app. De QR-code is nu de koppelcode; die werkt alleen in de NeedForHeat-app.

Koppel binnen 15 minuten (stap 5). Lukt dat niet, dan schakelt de module zichzelf weer uit en staat er **Uit** onderaan; druk dan opnieuw op de aan-knop.

## 5. Koppel de module met de app

Scan de koppelcode op het scherm **in de NeedForHeat-app** (niet met de camera van uw telefoon) en volg de app.

- Zodra de app verbonden is, hoort u een piep. Het scherm toont dan **Koppelen** met dezelfde stappen als de app: Bluetooth, Server, Wifi en Eerste meting.
- Kies een wifinetwerk op **2,4 GHz**. De meeste routers bieden dat naast 5 GHz. WPA2, WPA3 en WPA2/WPA3 gemengd werken allemaal.
- Houd de app open tot die meldt dat de eerste meting binnen is. Daarna toont het scherm de metingen:

![Module die meet: het scherm toont het stroomverbruik](../assets/measurements.jpg)

Wat alles op het scherm betekent, staat in de [veelgestelde vragen](../../../faq/), vraag 2.

## 6. Kijk of de module genoeg stroom krijgt

De module heeft een eigen oplaadbare batterij. De meeste slimme meters vanaf ongeveer 2016 laden die vanzelf op. Kijk na de eerste meting naar het batterijtje rechtsboven op het scherm:

- **een bliksem**: uw meter geeft de module stroom. U hoeft niets te doen.
- **balkjes**: uw meter geeft geen of te weinig stroom, en de module werkt op zijn batterij. Met een batterijhouder (BatteryBASE) gaat dat een paar weken goed; het scherm vraagt op tijd om nieuwe batterijen. Zonder batterijhouder: gebruik de USB-adapter.

**USB-adapter.** Steek de USB-C-kabel in de module en de adapter in een stopcontact in de buurt van de meter. Met de adapter heeft de module altijd genoeg stroom, welke slimme meter u ook heeft. Er zit er een bij als uw meetcampagne dat zo heeft gekozen; anders kunt u een eigen USB-C-kabel en USB-adapter gebruiken.

Staat er een melding in plaats van de metingen, zoals **niet gevonden** of **stuurt niets**? Zie de [veelgestelde vragen](../../../faq/), vraag 3.

## 7. Daarna

- De module is tussen de metingen meestal uit: het scherm blijft de laatste meting tonen. Geeft uw meter of de USB-adapter stroom, dan meet hij elke 5 minuten en verstuurt hij de metingen elk kwartier. Werkt hij op zijn batterij, dan meet hij elk kwartier en verstuurt hij de metingen om de 3 uur, in één keer. In de app ziet u wat voor uw module geldt.
- **Het menu** opent u door aan het wieltje te draaien. Staat de module uit, druk dan eerst kort op de aan/uit-knop: hij gaat aan en opent het menu.
- Uw andere apparaat in de onderste aansluiting blijft gegevens krijgen, ook als de module uit staat.

Lukt het niet? Zie de [veelgestelde vragen](../../../faq/).
