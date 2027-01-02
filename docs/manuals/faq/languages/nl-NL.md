# Slimmemetermodule - veelgestelde vragen

## 1. Wat meet de slimmemetermodule?

Elke 5 minuten (op zijn batterij elk kwartier) leest de module via de P1-poort van uw slimme meter:

- de standen van uw elektriciteitsmeter: verbruik en teruglevering, in het dal- en het normaaltarief;
- de stand van uw gasmeter;
- de DSMR-versie en het type van uw slimme meter.

Daarnaast de batterijspanning van de module, om te zien of hij genoeg stroom krijgt.

## 2. Wat staat er op het scherm?

![Scherm met de metingen](../assets/measurements.jpg)

- **Bovenaan**: wifi, de dag en tijd van de meting op het scherm, en de batterij van de module:
  - balkjes: de module werkt op zijn batterij; hoe meer balkjes, hoe voller;
  - een bliksem: de module krijgt stroom van de slimme meter of van de USB-adapter, en de batterij wordt opgeladen of is vol;
  - een plusje: de batterijhouder (BatteryBASE) laadt de batterij op uit zijn AAA-batterijen.
- **Midden**: **stroom** in kW: wat u op dat moment uit het net haalt. Een getal met een min ervoor betekent dat u terug levert, bijvoorbeeld met zonnepanelen.
- **Vakjes eronder**:
  - **DSMR**: de versie van uw slimme meter;
  - **2e lezer**: **ja** als een ander apparaat in de onderste aansluiting op dat moment gegevens vraagt, anders **nee**. Heeft u geen ander apparaat, dan staat er dus altijd **nee**;
- **Onderaan**: een wolkje met vinkje en **verstuurd**: alle metingen zijn verstuurd. Staat er een tijd, dan is er toen voor het laatst verstuurd en gaan de nieuwere metingen met de volgende keer mee. Een doorgestreept wolkje met *N metingen* betekent dat die metingen nog niet verstuurd zijn; de module bewaart ze en verstuurt ze later.

Het scherm ververst bij elke meting, dus de getallen zijn hooguit een kwartier oud.

## 3. Het scherm toont een melding in plaats van de metingen

Dan leest de module geen gegevens uit de meter. Op het scherm staat **slimme meter**, met groot daaronder wat er mis is en onderaan wat u kunt doen:

![Scherm met de melding dat de slimme meter niet gevonden is](../assets/meter-not-found.jpg)

- **niet gevonden**: de module ziet geen meter. Zit de korte kabel in de **bovenste** aansluiting van de module en in de P1-poort van de meter, allebei met een klik? Gebruik de kabel uit de doos: een andere kabel kan verkeerd om bedraad zijn.
- **stuurt niets**: de meter is aangesloten maar stuurt niets. Haal de kabel aan beide kanten even los en steek hem weer stevig in. Zit de kabel in de onderste aansluiting van de module? Wissel dan de kabels om: de kabel naar de meter hoort in de bovenste.
- **slecht contact**: de meter levert te weinig stroom, meestal door een stekker die niet goed contact maakt. Steek de kabel aan beide kanten opnieuw in.
- **overbelast**: de meter levert stroom aan de module en aan uw andere apparaat, en dat is samen te veel. De module laadt dan langzamer of niet; hij meet wel gewoon. Blijft de melding, gebruik dan de USB-adapter.
- **DSMR 2/3: USB nodig**: uw meter is ouder en levert geen stroom. Gebruik de USB-adapter (vraag 6).

Steekt u de kabel in een slimme meter die stroom levert (DSMR 4 of 5) binnen 10 minuten nadat **niet gevonden** verscheen, dan meet de module binnen enkele seconden. Kijk anders na de volgende meting, hooguit een kwartier later, of de melding weg is. Wilt u niet wachten: open het menu en kies **Nu meten**. Helpt het niet, neem dan contact op.

## 4. Ik had al een ander apparaat op de P1-poort

Bijvoorbeeld een energiemonitor, een slimme thermostaat of een kastje van uw energieleverancier. Steek de kabel van dat apparaat in de **onderste** aansluiting van de module. Het krijgt dan dezelfde gegevens als rechtstreeks uit de meter, ook als de module uit staat of slaapt.

Vraagt uw apparaat gegevens, dan staat op het scherm bij **2e lezer** het woord **ja**, en knippert het groene lampje naast de onderste aansluiting.

## 5. Wat betekenen de groene lampjes?

Naast elke aansluiting zit een groen lampje. Het knippert als er gegevens over die kabel gaan:

- **bovenste lampje**: de meter stuurt gegevens, omdat uw andere apparaat of de module erom vraagt. De meeste andere apparaten vragen doorlopend: dan knippert het lampje elke seconde (DSMR 5) of elke 10 seconden (oudere meters). De module zelf vraagt alleen om de 5 of 15 minuten even.
- **onderste lampje**: uw andere apparaat krijgt gegevens. Dat gaat buiten de module met scherm om, dus ook als die uit staat (bij DSMR 2 en 3 blijft het lampje dan donker).

Brandt het bovenste lampje continu terwijl de module aan staat, dan zit er waarschijnlijk geen kabel in de bovenste aansluiting, of stuurt de meter niets (vraag 3).

## 6. Krijgt de module genoeg stroom?

De module heeft een eigen oplaadbare batterij. Hoe die geladen wordt, hangt af van uw slimme meter (zie **DSMR** op het scherm):

- **DSMR 5** (de meeste meters vanaf ongeveer 2016): de meter laadt de module op via de P1-poort. In het batterijtje rechtsboven staat dan een bliksem. Om op te laden blijft de module na een meting een paar minuten aan.
- **DSMR 4**: de meter levert te weinig stroom om op te laden. De module heeft een batterijhouder (BatteryBASE) of de USB-adapter nodig.
- **DSMR 2 of 3**: de meter levert geen stroom. De module heeft een batterijhouder (BatteryBASE) of de USB-adapter nodig. Met deze meters is de module nog niet getest.

Hoe lang gaat een volle module mee als de meter hem niet oplaadt? Dit zijn schattingen; de proef loopt nog:

- zonder batterijhouder: ongeveer 10 dagen;
- met batterijhouder en 3 volle oplaadbare AAA-batterijen: ongeveer 3 weken;
- met batterijhouder en 3 nieuwe gewone (alkaline) AAA-batterijen: ongeveer 4 weken.

Oudere of niet helemaal volle batterijen en slecht wifi-bereik kunnen het korter maken.

Met de USB-adapter in een stopcontact heeft de module altijd genoeg stroom. In het menu onder **Batterij** ziet u hoe vol de batterij is en hoe lang hij nog meegaat.

Raakt de batterij leeg, dan vraagt het scherm op tijd om de USB-adapter aan te sluiten. Staat er rechtsonder **AAA leeg**, vervang dan de 3 AAA-batterijen in de batterijhouder.

## 7. Hoe koppel ik de module opnieuw met wifi?

Bijvoorbeeld bij een nieuwe router of een nieuw wifiwachtwoord:

1. Open het menu (vraag 8), kies **Wifi opnieuw** en daarna **Ja, wifi vergeten**.
2. De module start opnieuw en toont de QR-code met **Scan met app**.
3. Scan die QR-code in de NeedForHeat-app en volg de app.

Uw eerdere metingen blijven bewaard.

## 8. Wat staat er in het menu?

Draai het wieltje aan de zijkant omhoog of omlaag: het menu gaat open. Gebeurt er niets, dan staat de module uit: druk eerst kort op de aan/uit-knop aan de zijkant (niet het wieltje); hij gaat aan en opent het menu. Met omhoog en omlaag kiest u, met indrukken opent u:

- **Status**: naam en versie van de module, het wifinetwerk, wanneer er voor het laatst is verstuurd en hoeveel metingen nog wachten.
- **Batterij**: spanning, lading, of er voeding is en hoe lang de batterij nog meegaat. Met een batterijhouder ook de spanning van de AAA-batterijen.
- **Batterijpiep**: zet een piep aan of uit voor als de batterij bijna leeg is. De module piept dan bij elke meting drie keer kort, alleen tussen 8 en 21 uur. U moet dit bevestigen.
- **Nu meten**: de module meet en verstuurt meteen, en zoekt daarna nieuwe firmware. Is die er, dan haalt hij die op en start hij vanzelf opnieuw. Handig, bijvoorbeeld na het omsteken van een kabel.
- **Scherm verversen**: tekent het scherm volledig opnieuw, tegen vlekken door fel licht.
- **Info**: een QR-code naar deze handleiding.
- **Wifi opnieuw**: de module vergeet het wifinetwerk en toont de QR-code (vraag 7). U moet dit bevestigen.
- **Uitzetten**: de module zet zichzelf uit tot u kort op de aan/uit-knop drukt (vraag 10). U moet dit bevestigen.
- **Herstarten**: de module start opnieuw. U moet dit bevestigen.
- **terug**: terug naar de metingen. Dat gebeurt ook vanzelf, een halve minuut nadat u het wieltje voor het laatst gebruikte.

## 9. Het wieltje of het scherm reageert niet

Tussen twee metingen staat de module meestal uit, om stroom te sparen. Het e-inkscherm houdt het laatste beeld vast, ook zonder stroom: de module lijkt wakker, ook als hij dat niet is.

- **Het scherm toont de metingen**: druk kort op de **aan/uit-knop aan de zijkant**. De module gaat aan en opent het menu.
- **Het scherm toont een QR-code met *Info? Scan!*, zonder *Uit* en *Zet aan***: de module is uitgezet (vraag 10). Druk kort op de aan/uit-knop.
- **Het scherm toont *Info? Scan!* met onderaan *Uit* en *Zet aan***: de module is nog niet gekoppeld en staat uit. Druk kort op de aan/uit-knop en koppel hem met de app (zie de installatiehandleiding).
- **Het scherm verandert niet meer**: houd het wieltje 10 seconden ingedrukt. Na twee piepjes start de module opnieuw en wordt het scherm volledig opnieuw getekend.

Reageert de module ook dan niet, dan is de batterij waarschijnlijk leeg: sluit de USB-adapter aan (vraag 6). Helpt dat niet, neem dan contact op.

## 10. Hoe zet ik de module uit, en weer aan?

Normaal hoeft dat niet: de module zet zichzelf tussen twee metingen uit. Vraagt de onderzoeker u de module uit te zetten, bijvoorbeeld aan het eind van de meetperiode:

1. Open het menu (vraag 8).
2. Kies **Uitzetten** en daarna **Ja, uitzetten**.
3. U hoort een lange piep en het scherm toont een QR-code met **Info? Scan!**. De module meet en verstuurt nu niets meer, ook niet aan de USB-adapter.

Uw andere apparaat in de onderste aansluiting blijft gewoon gegevens krijgen.

Weer aanzetten: druk kort op de aan/uit-knop. De module gaat aan en meet weer zoals daarvoor. Zit hij in een slimme meter die stroom levert (DSMR 4 of 5), dan meet hij meteen. Voor de tijd dat hij uit stond, zijn er geen metingen.

## 11. Ik heb de oudere slimmemetermodule: een zwart kastje met een K-knop

Die werkt aan een USB-adapter en heeft geen scherm. Elke keer dat hij de meter uitleest, knippert een lampje twee keer groen; lukt het niet, dan twee keer rood.

Opnieuw koppelen met wifi:

![wifi-reset van de oudere slimmemetermodule](../assets/p1-gateway-wi-fi-reset.jpg)

1. Houd de K-knop ingedrukt (u voelt een duidelijke klik).
2. Laat de knop los na ruim 10 seconden, nadat u een groen lampje 5 keer heeft zien knipperen (in fel licht ziet u het misschien niet).
3. Scan in de NeedForHeat-app de QR-code van de slimmemetermodule opnieuw en volg de app.

## 12. Waar vind ik technische informatie?

De broncode staat op GitHub: [needforheat-p1-reader-firmware](https://github.com/energiegedrag-nl/needforheat-p1-reader-firmware). Het ontwerp van het aansluitblok: [needforheat-p1-base-hardware](https://github.com/energiegedrag-nl/needforheat-p1-base-hardware).

## Andere vragen?

Neem contact op met de organisatie die uw meetcampagne uitvoert; de contactgegevens staan onder **Info** in de NeedForHeat-app.
