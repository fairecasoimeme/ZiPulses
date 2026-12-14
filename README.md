# ZiPulses
Compteur d'impulsions communiquant en ZigBee 3.0.  
Le ZiPulses est disponible en boutique :  
[Boutique LiXee](https://lixee.fr/)

## Sommaire

* [Description](#description)  
* [Fonctionnement](#fonctionnement)
   * [Appairage](#appairage)
   * [le capteur est appairé](#le-capteur-est-appair%C3%A9)
* [Boitier](#boitier)
* [PCB](#pcb)
* [Installation](#installation)
   * [Alimentation](#alimentation)
   * [Impulsions](#impulsions)
* [Voyant lumineux](#voyant-lumineux)
* [MAJ non OTA](#mise-%C3%A0-jour-du-firmware-non-ota)
* [Clusters](#clusters)
   * [Clusters list](#clusters-list)
   * [Basic Cluster](#basic-cluster-0x0000)
   * [PowerConfiguration Cluster](#powerconfiguration-cluster-0x0001)
   * [TemperatureMeasurement Cluster](#temperature-measurement-0x0402)
   * [SimpleMetering Cluster](#simple-metering-0x0702)
   * [Tableau unité](#tableau-dunité-de-mesure)
* [Intégrations](#intégrations)
   * [Jeedom](#jeedom)
   * [Domoticz](#domoticz)
   * [HomeAssistant](#home-assistant)
   * [Eedomus](#eedomus)
* [Changelog](#changelog)

## Description

L'appareil **ZiPulses** permet de récupérer les impulsions d'un compteur pour créer un index et le transmettre à un coordinateur Zigbee.  
**ZiPulses** est un capteur Zigbee de type "ZED" (Zigbee End Device). Il ne peut donc pas router les informations des autres capteurs et nécessite des périodes d'endormissement afin de préserver sa consommation d'énergie.  
  
**ZiPulses** peut être alimenté de deux façons:  
* avec une pile CR2450 (3V - 500mAh) pour les modèles de ZiPulses < HW v2.0 (<2026)/ avec une pile CR2477 (3V - 1000mAh) pour les modèles à partir de HW v3.0 (2026)
* avec une alimentation externe de 5V à 12V

### Fonctionnement

#### Appairage

##### Si le produit n'est associé à aucun réseau zigbee
* ZiPulses se mettra en mode appairage dès la mise sous tension. (la Led clignote rapidement)
* ZiPulses se mettra en mode appairage à chaque appuie sur le bouton "Link". (la Led clignote rapidement)

##### Si le produit est déjà associé à un réseau zigbee
* ZiPulses fera un "rejoin" à chaque mise sous tension.
* Pour sortir d'un réseau, il faut rester appuyer sur le bouton "Link" pendant 10 sec. Il se remettra automatiquement en mode appairage. (la Led rapidement)

#### Le capteur est appairé

##### Juste après l'appairage ou Rejoin
* Le capteur ZiPulses reste éveillé environ 10 secondes (à partir du firmware v11 : 15 secondes, prolongées tant que le coordinateur lui envoie des requêtes) afin que le coordinateur zigbee puisse faire un bind sur les clusters : 0x0001, 0x0402, 0x0702 ou interroger le capteur
⚠️ **(avant le firmware v11) Il est recommandé d'appuyer régulièrement sur le bouton (pendant 2 secondes toutes les secondes) lors de l'appairage**

##### ZiPulses n'est pas sollicité
* Le capteur va se réveiller et s'endormir toutes les 60 secondes
* Le capteur envoie toutes les 2 heures, la tension de batterie, la temperature et le dernier index
* (A partir du firmware v8.0) le capteur envoie la tension de batterie, la temperature et le dernier index toutes les minutes uniquement s'il y a eu des impulsions.

##### ZiPulses reçoit des impulsions
* (avant le firmware v8.0) Le capteur est reveillé. Il incrémente l'index, sauvegarde en mémoire et l'envoie au coordinateur
* (à partir du firmware v8.0) Le capteur est reveillé. Il incrémente l'index et sauvegarde en mémoire.

##### Appuie sur le bouton
* (avant le firmware v8.0) le capteur est réveillé et retente une connexion si déconnecté
* (à partir du firmware v8.0) le capteur est réveillé, tente une connexion si déconnecté et envoie les infos du capteur si connecté.

⚠️ **Pour que des requêtes manuelles du coordinateur vers le ZiPulses soit prises en compte, il est indispensable d'appuyer sur le bouton "Link" (1 seule fois) juste après le lancement de la requête ZigBee (afin de le réveiller). Cette technique est notamment indispensable pour modifier le coefficient multiplicateur de l'index et/ou l'unité de mesure par exemple.**  

## Boitier

### Photos 
<img src="https://github.com/fairecasoimeme/ZiPulses/blob/master/Doc/photos/ZiPulses_antenne_face.jpg" width="800" title="test">  
<img src="https://github.com/fairecasoimeme/ZiPulses/blob/master/Doc/photos/ZiPulses_antenne.jpg" width="800">  
<img src="https://github.com/fairecasoimeme/ZiPulses/blob/master/Doc/photos/ZiPulses_without_antenne.jpg" width="800">  
<img src="https://github.com/fairecasoimeme/ZiPulses/blob/master/Doc/photos/ZiPulses_without_antenne_cache.jpg" width="800">  


### Exemple de schema montage
<img src="https://github.com/fairecasoimeme/ZiPulses/blob/master/Doc/photos/ZiPulses_schema.jpg" width="800">  

## PCB

Les PCB ci-dessous ne sont pas forcément contractuels. Ils peuvent légèrement être modifiés en fonction des évolutions mais les fonctions seront similaires

### Face 1

<img src="https://github.com/fairecasoimeme/ZiPulses/blob/master/Doc/photos/face1_components.jpg" width="400">  
  
Magenta : MCU zigbee  
Bleu : régulateur 3.3V  
Jaune : Connecteur antenne externe

### Face 2

<img src="https://github.com/fairecasoimeme/ZiPulses/blob/master/Doc/photos/face2_legend.jpg" width="400">  


## Installation

### Alimentation
Comme vu plus haut, il existe 2 modes d'alimentation qui ne peuvent fonctionner en même temps.  

#### Alimentation externe
Par défaut, l'appareil est en mode alimentation externe. 
Tout d'abord, il faut vérifier que le Switch alimentation (visible [ici](#face-2)) est bien positionné sur **REG** (comme régulateur)  
Ensuite, il faut brancher sur les connecteurs d'alimentation noté **VIN** et **GND**, les fils d'alimentation.  
⚠️ **La tension aux bornes doit être comprise entre 5 et 12 VDC.**

⚠️  **Piles sur le bornier (à partir de HW v2.0, v0.7 sur PCB) : en mode REG, le bornier passe par le régulateur puis par une diode, qui fait perdre quelques centaines de mV. Le module ne démarre plus de façon fiable sous environ 3,0 V sur VIN : 2 piles alcalines ne suffisent donc pas. Voir [Alimentation sur piles externes](#alimentation-sur-piles-externes).**  

#### Réglage du mode d'alimentation (pile ou secteur)
Le module ne sait pas détecter seul s'il est alimenté par le bornier ou par une pile : il se règle depuis zigbee2mqtt. Par défaut, il fonctionne en mode pile, comme avant (consommation minimale).
En mode secteur, il se réveille toutes les 5 secondes pendant une consommation (et une minute après la dernière impulsion) pour envoyer l'index rapidement, et il se reconnecte au réseau sans attente croissante. Le pourcentage de pile est alors toujours annoncé à 100 %.
Le réglage passe par l'attribut standard `BatterySize` du cluster Power Configuration (0 = pas de pile = secteur). Pour l'avoir dans zigbee2mqtt sous la forme d'un choix `power_mode` (`battery` / `mains`), copier le fichier `zigbee2mqtt/zipulses.mjs` dans le dossier `external_converters` de zigbee2mqtt, puis redémarrer zigbee2mqtt. Le module dormant la plupart du temps, appuyer sur son bouton juste avant de changer le réglage.

#### Alimentation sur pile

Tout d'abord, il faut vérifier que le Switch alimentation (visible [ici](#face-2)) est bien positionné sur **BAT** (comme Battery)  
Ensuite, il faut introduire une pile de type (CR2450 ou CR2477 selon version) dans l'emplacement en respectant la polarité. (+ en haut et - en bas)

#### Alimentation sur piles externes

Pour plus d'autonomie, on peut remplacer la pile bouton par un support de piles externe. Deux branchements sont possibles :

**1. Sur le bornier VIN / GND, switch sur REG** (sans soudure)
* 3 piles alcalines AA (LR6) en série : 4,5 V neuves, encore environ 3,0 V à 1,0 V par pile, donc presque toute la capacité est utilisée. C'est la solution la plus simple.
* 2 piles lithium AA (Li-FeS2) en série : fonctionne, leur tension reste stable autour de 3,2 à 3,6 V et elles supportent bien le froid, mais avec peu de marge en fin de vie (le module s'arrête quand elles passent sous environ 3,0 V).
* **2 piles alcalines ne suffisent pas** (voir la remarque ci-dessus sur la diode).
* Le module mesure sa propre alimentation après le régulateur : la tension annoncée reste vers 3,0 V (100 %) jusqu'à ce que les piles soient presque vides, puis il s'arrête en peu de temps, sans prévenir avant.

**2. En direct, sans régulateur, switch sur BAT et sans pile bouton** (solution conseillée pour 2 piles)
* Brancher le support sur les contacts de la pile bouton (+ en haut, - en bas) ou sur les plots **3V3** et **GND** du port de programmation.
* La puce est alimentée directement par les piles et fonctionne jusqu'à environ 2 V : la capacité est presque entièrement utilisée, sans la consommation du régulateur, et la tension / le pourcentage annoncés sont bien ceux des piles.
* ⚠️ **3,6 V MAXIMUM** : 2 piles alcalines ou une CR123A conviennent. **Pas 2 piles lithium AA** (environ 1,8 V chacune neuves, donc à la limite ou au-dessus des 3,6 V), et jamais 3 piles.
* ⚠️ Ne jamais mettre la pile bouton en même temps qu'une alimentation externe.

Exemple de piles avec support (branchement en direct) : 
* Soit 2 piles LR6 AA en série (env 1500mAh) [support](https://www.lextronic.fr/boitier-coupleur-pour-2-piles-aaa-lr3-64605.html)   
* Soit 2 piles LR14 en série (env 8000mAh)  [support](https://www.conrad.fr/fr/p/support-de-pile-2x-lr14-c-goobay-45834-raccordement-a-souder-l-x-l-x-h-62-x-56-x-23-mm-615668.html?refresh=true)  
* Soit 2 piles LR20 en série (env 16000 mAh)  [support](https://fr.aliexpress.com/item/32235908591.html)  
* Soit une pile CR123A (env 1500mAh)  [support](https://fr.aliexpress.com/item/32901118515.html)  
Il y a surement d'autres techno/type de piles mais j'ai mis les plus usuelles / moins chères. Il faut juste respecter la tension de 3V à 3.6V **MAX**  
Bien entendu, les capacités dépendent des marques, de l'environnement et du type d'utilisation. Il est conseillé de prendre 70-80% de la vraie valeur.  

![1693322718749](https://github.com/fairecasoimeme/ZiPulses/assets/22256438/07c31ca3-568d-4eac-a330-a3a838c7d936)  
                                                                                       _Exemple de montage_

Sachant que la pile CR2450 d'origine contient environ 500mAh, vous pouvez calculer (en fonction de vos utilisations) l'autonomie du ZiPulses avec vos nouvelles piles

Sur le bornier VIN / GND (switch sur REG), prendre une pile de plus : 3 piles alcalines en série au lieu de 2 (voir ci-dessus).

### Impulsions
Le ZiPulses est en mesure de détecter les impulsions (créneau bas) à partir de 20ms environ. (à partir du firmware V5.0)
Le ZiPulses est en mesure de détecter les impulsions à partir de 20ms jusqu'à 500 ms environ. La fréquence des impulsions détectable doit être supérieure à 500ms (à partir du firmware V8.0)


#### Compteur GAZPAR
<img src="https://github.com/fairecasoimeme/ZiPulses/blob/master/Doc/photos/ZiPulses_compteur_gazpar.JPG" width="400">  
<img src="https://github.com/fairecasoimeme/ZiPulses/blob/master/Doc/photos/ZiPulses_gazpar_JAE.jpg" width="400">  

⚠️ **Attention, le ZiPulses n'a pas le marquage ATEX. Pour des raisons de sécurité, il faut utiliser un connecteur JAE marqué compatible Gazpar. Il est aussi recommandé de placer le ZiPulses à l'extérieur du coffret où se trovue le compteur Gaz.**  


#### Compteur / débimètre eau  

##### Avec sortie impulsion de type ILS (lamelles métallique)
<img src="https://github.com/fairecasoimeme/ZiPulses/blob/master/Doc/photos/ZiPulses_compteur_eau.JPG" width="400">  

##### Avec sortie impulsion (Transistor ou Mosfet)
<img src="https://github.com/fairecasoimeme/ZiPulses/blob/master/Doc/photos/ZiPulses_compteur_counter_mosfet.jpg" width="400">  

## Voyant lumineux

Voici les différentes possibilités :  

### La LED bleue est éteinte 

* Le capteur est endormi ou non sollicité

### La LED bleue s'allume puis s'éteint 
* le capteur a reçu une impulsion
* le capteur est appairé et le bouton link a été actionné.

### La LED bleue clignote 
* le capteur n'est pas encore appairé

### La LED bleue est allumé constamment
* le bouton "Link" est appuyé sans être relaché
* le capteur est planté et nécessite un reset

## Mise à jour du Firmware (non OTA)

Tout d'abord, il faut dévisser le boitier afin de sortir la carte électronique.
Ensuite, il faut brancher le module USB TTL (CP2102 dans l'exemple) sur le **ZiPulses** comme sur la photo. 

⚠️ **Les broches se relient à celles de même nom : RX sur RX, TX sur TX, GND sur GND et 3V3 sur 3V3** (et non RX sur TX comme c'est l'usage en UART). Si RX et TX sont croisés, l'outil de flashage affiche `Error opening connection: Read error`.  

<img src="https://github.com/fairecasoimeme/ZiPulses/blob/master/Doc/photos/ZiPulses_update.jpg" width="400">  
<img src="https://github.com/fairecasoimeme/ZiPulses/blob/master/Doc/photos/ZiPulses_update_legend.jpg" width="400"> 

Une fois que les branchements sont OK, il suffit d'insérer sur votre ordinateur la clef USB en maintenant le bouton **Flash** puis relacher.
L'utilisation d'une rallonge USB peut se révéler plus pratique pour faire la mise à jour.

**Sous Windows**  
* Télécharger et installer (si nécessaire) les pilotes du module USB TTL [ici](https://www.silabs.com/developers/usb-to-uart-bridge-vcp-drivers?tab=downloads)
* Télécharger et installer [l'outil de flashage](https://github.com/fairecasoimeme/ZiGatev2/raw/master/Tools/JN-SW-4407-DK6-Flash-Programmer.zip).
* Télécharger le firmware souhaité : (https://github.com/fairecasoimeme/ZiPulses/releases)
* Ouvrir une console
* Aller dans le répertoire de l'outil de flash
* Lancer la commande suivante :
  
Sans remise à zéro (Conserve les appareils déjà appairés):  
`DK6Programmer -s COMXX -P 500000 -Y -p <NOM_DU_FIRMWARE.bin>`  

Avec remise à zéro (Efface toutes les données (appairages compris)):  
`DK6Programmer -s COMXX -P 500000 -e FLASH -Y -p <NOM_DU_FIRMWARE.bin>`  

**Sous Linux x86_64**
* Télécharger et extraire [l'outil de flashage](https://zigate.fr/wp-content/uploads/2021/05/x86_64.tar) :
  ```
  wget https://zigate.fr/wp-content/uploads/2021/05/x86_64.tar
  tar -xvf x86_64.tar
  ```
* Installer les dépendances de l'outil de flashage :
  ```
  sudo apt-get update
  sudo apt-get install libncurses5 libusb-1.0-0 libftdi1 libudev1
  ```
* Télécharger le firmware souhaité : (https://github.com/fairecasoimeme/ZiPulses/releases)
* Lancer une des commandes suivantes (on suppose que le module USB TTL est /dev/ttyUSB0) :

  Sans remise à zéro (Conserve les appareils déjà appairés) :  
  `DK6Programmer -s /dev/ttyUSB0 -P 115200 -Y -p <NOM_DU_FIRMWARE.bin>`  
  Avec remise à zéro (Efface toutes les données (appairages compris)) :  
  `DK6Programmer -s /dev/ttyUSB0 -P 115200 -e FLASH -Y -p <NOM_DU_FIRMWARE.bin>`  

## Clusters

### Clusters List

|Num (Hexa)|Name|I/O| Comment|
|----------|----|---|--------|  
|0x0000|Basic|I||
|0x0001|PowerConfiguration|I| Doit être "bind" pour recevoir les trames|
|0x0003|Identify|I||
|0x0402|Temperature Measurement|I|Doit être "bind" pour recevoir les trames|
|0x0702|Simple Metering|I|Doit être "bind" pour recevoir les trames|

### Basic Cluster (0x0000)

|attribut|Name|Value|
|------|----------|------|
|0x0000 |ZCLVersion|0x0003|  
|0x0001 | ApplicationVersion|0x0001|  
|0x0002 | StackVersion|0x0002|
|0x0003 | HWVersion|0x0001|
|0x0004 | ManufacturerName|LiXee|
|0x0005 | ModelIdentifier|ZiPulses|
|0x0006 | DateCode|20221110|
|0x0007 | PowerSource|0x03|
|0x4000 | SWBuildID| 4000-01|

### PowerConfiguration Cluster (0x0001) 
|attribut|Name|Right|Value|
|------|----------|------|------|
|0x0020 | BatteryVoltage|RO|| 
|0x0021 | BatteryPercentageRemaining|RO| (From V6)| 

### Temperature Measurement (0x0402)

La temperature n'est pas précise mais elle peut être utile pour prévenir du gel. (surtout pour les compteurs d'eau)
La valeur est en centième de degré.
|attribut|Name|Right|Value|
|------|----------|------|------|
|0x0000 |Temperature|RO|xxxx °c|  

### Simple Metering (0x0702) 
|attribut|Name|Right|Type|Value|Comment|
|------|----------|------|------|------|------|
|0x0000 | CurrentSummationDelivered|RO|Uint48| | Index principal (nombre d'impulsions enregistrés uniquement)|
|0x0100 | CurrentTier1SummationDelivered|RO|Uint48| | Index calculé (nombre d'impulsions X coefficient multiplicateur) ou (nombre d'impulsions / coefficient diviseur) en fonction des paramétrages|
|0x0300 | unitOfMeasure|RW|Enum8| 0 (kWh) par defaut |Unité de mesure pour les impulsions. Pour choisir la bonne unité de measure cf [Tableau de mesures](#tableau-dunit%C3%A9-de-mesure)|
|0x0301 | Multiplier|RW|Uint24| 1 par defaut | Coefficient multiplicateur pour les impulsions|
|0x0302 | Divisor|RW|Uint24| 1 par defaut | Coefficient diviseur pour les impulsions|

#### Tableau d'unité de mesure
|value|Description|
|------|----------|
|0|kWh|
|1|m3|
|2|ft3|
|3|ccf|
|4|US gl|
|5|IMP gl|
|6|BTUs|
|7|L (litre)|
|8|kPA (jauge)|
|9|kPA (absolu)|
|10|kPA (absolu)|
|11|sans unité|
|12|MJ|
|13|kVar|
|14 ... 127|Réservé|

## Intégrations 

### Jeedom  

Compatible avec le plugin zigbee.

### Domoticz  

Compatible avec le plugin Zigbeefordomoticz en version 7.1.003 (et ultérieures)
- Device de type compteur (permettant de choisir le type et donc l'unité, mais aussi l'offset, le diviseur,...)
- Remonte également un device température et un device tension de la pile/alim externe, mis à jour toutes les deux heures (indiquera donc 0°C et 0V pendant les deux premières heures)

### Home-assistant

#### ZHA

Nativement compatible avec ZHA.

⚠️ Pour changer les coefficients multiplicateurs / diviseurs et l'unité de mesure il faut suivre la procédure suivante :  

1- Sélectionner l'appareil puis lancer l'outil de gestion de l'appareil.  
![image](https://user-images.githubusercontent.com/22256438/229559210-a08427b8-e95a-4a68-96fc-da6452c1290b.png)  

2- Sélectionner le cluster **"Metering"** et l'attribut correspondant à **"Multiplier"**, **"Divisor"** ou **"unit_of_measure"**  
![image](https://user-images.githubusercontent.com/22256438/229560149-3be40328-a486-42f1-b38f-953c2d8d829f.png)

3- Inscrire la valeur souhaitée et appuyer sur **"Ecrire l'attribut"**.  
4- Enfin, Appuyer sur le bouton "Link" du ZiPulses pour réveiller l'appareil pour l'enregistrement.  

#### Z2M

Nativement compatible depuis la version [1.30.3-1](https://github.com/Koenkk/zigbee2mqtt/releases/tag/1.30.3)

⚠️ Pour changer les coefficients multiplicateurs / diviseurs et l'unité de mesure il faut suivre la procédure suivante :  
  
1- Dans l'onglet **"Expose"**, sélectionner le bon coefficient et dans l'instant, appuyer sur le bouton "link" du ZiPulses.  
2- Vérifier que le coefficient a bien été enregistré en changeant d'onglet ou en rafraichissant la page.  
3- Si le coefficient a bien été validé, il faut aller dans l'ongle **"A propos"** puis cliquer sur le logo jaune de reconfiguration.  
![image](https://user-images.githubusercontent.com/22256438/229558488-f8e09263-ede3-404c-b1c0-d7eb6d0d3bb4.png)

4- Une fois validé, vous devez voir apparaître **"configuring"** en vert en haut à droite.  
5- Il faut ensuite appuyer sur le bouton "Link" du ZiPulses et vous devriez voir **"successfully configured"**  
![image](https://user-images.githubusercontent.com/22256438/229558046-7f50f0c5-f575-4f76-a7df-8d29b627130c.png)

Si rien n'apparait, redémarrer zigbee2mqtt et refaire la procédure    
  
Normalement, le nouveau coefficient doit s'appliquer correctement.  

### EEdomus

[Documentation](https://doc.eedomus.com/view/ZiPulses)

## Changelog

### Version 0012.3

**Pre-release for testing.** Goal: the index is always sent, even if the Zigbee stack runs out of message buffers.

* Safety restart when the ZCL message buffers stay full: on the bench, the 5 buffers ended up held and the index could no longer be sent (ZPS error 0x81, no free APDU) until the device was reset. If no buffer can be allocated again at least 60 s after a first failure, the device saves its counter and restarts; it stays on the network, no new pairing, and the counted index is kept (a pulse arriving during the restart itself can be missed). The restart comes at the next failed send: about one minute later if the index changed, up to about 4 h without pulses (second full report). A brief full pool (full report) does not trigger it. The cause of the held buffers is not found yet
* Debug build: free ZCL buffers printed at each timer wake, and the content of each used buffer when none is left, to find the frames that are never released

### Version 0012.2

**Pre-release for testing.** Goal: a coordinator interview without lost messages, and less radio time at the end of pairing.

* Fix index going back by 1 to 3 in zigbee2mqtt during a flow (introduced in v12.1 by #66): only one index frame at a time in the Zigbee stack, the device stays awake until its acknowledgement or final failure (10 s at most), and an index that changed meanwhile goes out right after (#74, thanks @swknf)
* Zigbee MAC management queue (MLME) enlarged from 4 to 8 entries: during the coordinator interview, MAC confirms and indications were dropped (ZPS error 3, queue overrun)
* Fix end of pairing / rejoin: the 1 s window opened after the full report no longer replaces the 2 s window waiting for the index acknowledgement (a coordinator reply then kept the radio on 5 s more)
* Fix button press: the index acknowledgement no longer keeps the radio on 5 s more (about 0.5 s awake instead of 5.6 s)
* Pairing with a coordinator that missed the Device Announce (no interview after a successful join): when the pairing or rejoin window ends and the metering cluster is not bound, the device re-sends its Device Announce once and listens 5 s more
* Debug build: the ZPS error trace names the overrun queue, and the cause of each restart (power-on, reset pin, brown-out, watchdog, software) is printed at boot

### Version 0012.1

**Pre-release for testing.** Goal: index sent during a flow and acknowledged by the coordinator, pairing that always completes, and lower battery use.

* Index sent during a flow, not only at its end: going back to sleep after a pulse keeps the remaining time of the periodic wake instead of restarting a full period, and a periodic wake missed while awake is caught up (#65, thanks @swknf)
* Index sent directly to the coordinator with an APS acknowledgement and resent at the next wake until confirmed: no longer depends on the binding made at pairing (#63, #66, thanks @swknf)
* Battery / mains power mode, set from zigbee2mqtt with the standard `BatterySize` attribute (0 = mains). On mains: wake every 5 s during a flow, index sent within a second of the first pulse, rejoin at every wake, battery reported at 100 %. Battery mode unchanged and remains the default (#68, thanks @swknf)
* No radio poll at every pulse any more (#69, thanks @swknf)
* Full report no longer cut by the forced sleep: 1 s poll window after it instead of a single poll (#70, thanks @swknf)
* Zigbee stack event queue enlarged from 2 to 8 entries: a burst of events no longer loses a received frame (#71, thanks @swknf)
* LED: a single 50 ms flash at each pulse instead of staying on while awake (#72, thanks @swknf)
* Build without traces: no more output on the serial port (driver messages kept the CPU awake) (#73, thanks @swknf)
* Builds without warnings with MCUXpresso 25.6 / GCC 14 as well as MCUXpresso 11.2 (#67, thanks @swknf)
* Fix pairing loop with some coordinators (seen with Z-Stack after a forced remove and a factory reset): when the Trust Center link key exchange fails, the device now stays on the network instead of leaving and joining again every 25 s
* Fix coordinator configuration never completing (Z2M "bindRsp after 10000ms"): while the metering cluster is not bound, the device polls for 3 s after its periodic report so the coordinator's bind requests are received

### Version 0012

* Fix missed pulses with long contacts (meter magnet, open collector): the contact is now tracked in both directions, each closure is counted once and the real level is checked before sleep (#62, thanks @swknf)
* Fix link button release detection: a bounce while pressed could keep the button scan running and prevent sleep
* Fix rejoin started twice: when the stack loses its parent, the recovery start is no longer handled as a failure (no second rejoin from a wake or a button press while one is running)
* Safety net: a join / rejoin / polling phase longer than 5 min no longer blocks the forced sleep (a lost end event could keep the device awake and drain the battery)
* Fix 10 s button press during a failing rejoin: the leave timeout is no longer cancelled, the device always erases its data and reboots
* Battery percentage rescaled for the real voltage: 3.0 V and above = 100 %, 2.2 V = 0 % (a new battery read 70 % in v11)
* Battery voltage and temperature measured before sending the reports (the voltage dropped right after a radio transmission)
* LED kept off during an automatic rejoin (only lit when the button is pressed)

### Version 0011

* Fix pairing / interview / bind
  * never force sleep while joining, rejoining or during the pairing window (it aborted the scan, the join or the interview)
  * keep polling right after association (TC key exchange): the coordinator interview (simple descriptor...) no longer times out
  * pairing window is now 15 s (time based), extended up to 5 s after the last message received from the coordinator
  * 3 s polling window after a rejoin or a button press (to receive pending requests)
  * send index, battery voltage, battery percentage and temperature to the coordinator at the end of the pairing / rejoin, to show the device is working
* Fix device staying awake (LED blinking) after a TC key exchange failure during pairing
* Fix re-pairing after a leave: button press always restarts network steering when not in a network
* Fix 10 s button press (leave and reset): the device stays awake until the leave is confirmed (3 s timeout), then always erases its data and reboots (it could stay half reset: data erased but still on the network)
* Save battery on join / rejoin failure
  * not paired: 3 network scans then sleep until the next button press (no more endless scan / reset loop)
  * paired but coordinator unreachable: no more network steering + reset loop, rejoin retried on wake with a backoff (1, 2, 4 ... 32 min)
  * LED switched off when joining fails
* Keep-alive: poll the parent with each 2-hour report, so the coordinator does not drop the device when there are no pulses for several days
* Fix battery voltage measurement: real millivolts (values are about 10 % lower than v10), percentage always consistent with the voltage
* Debug console disabled (lower consumption, better pairing)
* Reboot (keeping network settings) instead of factory reset when the device cannot sleep for too long
* Fix immediate report buffer handling (one buffer per attribute report)

### Version 0010

* Fix sleep management
  * force sleep when the sleep check keeps failing (no more stuck awake)
* Fix poll method and reconnection
  * limit poll retries on NO_ACK
  * stop polling as soon as no more data is pending
* Send index only when the button is pressed

### Version 0009

* Enhance rejoin procedure (retries, then reboot)
* Don't sleep while the button is being scanned

### Version 0008

* Fix Pulses detection
  * detect pulses between 30ms and 500ms
  * detect pulses every 500ms
* change send packet delay to save energy
  * Send packets every 60 sec if new pulses exists.
  * don't send packet every pulses anymore
* Send datas when button is pressed (only if paired)
* Send datas on main task
* Enhance rejoin procedure

### Version 0007

* Fix Rejoin failure issue 
* Fix sleep process
* Increase max simultaneaous ack. Less packet resending 

### Version 0006

* Add battery percentage remaining attribute / reporting (cluster : 0x0001 / attribute : 0x0021)
* Fix consumption leak when led is ON in sleeping mode
* Fix consumption leak when impulsion is locked (need to unsold hardware pullup)
* Fix voltage accuracy
* Fix temperature accuracy
* Disable debug console
  
### Version 0005    

* Fix debounce pulses to 20ms

### Version 0004    

* Change debounce (on pulses) management. Useful for some counters
* Send report earlier (on press instead of release)

### Version 0003  

* Add divisor coefficient to counter

### Version 0002

* Add watchdog for software timer too long
* Add stopwaketimer
* Optimisze cleaning before sleep
* Fix debouncing button
* Fix manufacturer name length
* Delete OTA Config

### Version 0001 (Initial version)

