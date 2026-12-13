# MEDSENSOR

MEDSENSOR è un'applicazione desktop in C++ e Qt per simulare e visualizzare serie temporali di parametri fisiologici. Permette di creare profili utente, associare sensori virtuali e osservare l'evoluzione dei valori su grafici aggiornati durante la simulazione. La demo genera dati sintetici e funziona senza sensori fisici.

## Funzionalità

- Crea, modifica ed elimina profili utente con nome ed età.
- Aggiungi, rinomina e rimuovi i sensori associati a ciascun profilo.
- Cerca utenti e sensori per nome o ID e filtra i sensori per tipo.
- Avvia e arresta la simulazione del sensore selezionato. La demo genera circa un campione al secondo, avanzando di un minuto per ogni campione nel tempo simulato.
- Salva profili, sensori e misurazioni in un file JSON locale e riaprilo dall'applicazione.

| Sensore virtuale | Serie visualizzate | Unità |
| --- | --- | --- |
| Frequenza cardiaca | Frequenza cardiaca | bpm |
| Saturazione dell'ossigeno | Livello di ossigeno nel sangue (SpO₂) | % |
| Pressione arteriosa | Pressione sistolica e diastolica | mmHg |

## Compilazione e avvio

Il progetto usa **C++17**, **qmake**, **Qt Widgets** e **Qt Charts**. L'archivio include una configurazione di build per **Qt 6.7.2 Desktop con MinGW a 64 bit** su Windows.

1. Installa Qt 6 Desktop, Qt Charts e un compilatore C++17 compatibile con il kit Qt. Su Windows puoi usare il kit Desktop MinGW a 64 bit.
2. In Qt Creator, apri [`PROGETTOPAO/PROGETTOPAO.pro`](PROGETTOPAO/PROGETTOPAO.pro).
3. Seleziona il kit Desktop e configura una nuova directory di build locale.
4. Premi **Run** per compilare il progetto e aprire la finestra **Health Monitoring System**.

## Prova la simulazione

1. Apri **User → Create User**, inserisci un nome di prova e un'età, quindi conferma.
2. Nel profilo appena creato, seleziona **Show Charts**.
3. Usa **Add Sensor** per scegliere un tipo di sensore e assegnargli un nome.
4. Seleziona il sensore e premi **Start**. Attendi qualche secondo per vedere i campioni sul grafico, poi premi **Stop**.
5. Seleziona **File → Save As** per salvare il file JSON. Usa **File → Open** per ricaricarlo.

## Struttura del codice

| Percorso | Responsabilità |
| --- | --- |
| [`PROGETTOPAO/main.cpp`](PROGETTOPAO/main.cpp) | Inizializza Qt e apre la finestra principale. |
| [`PROGETTOPAO/model/`](PROGETTOPAO/model/) | Definisce profili, sensori e misurazioni. `AppDataManager` gestisce ricerca e persistenza JSON, `SensorFactory` crea i sensori e `DemoSimulation` genera i campioni su un thread dedicato. |
| [`PROGETTOPAO/view/`](PROGETTOPAO/view/) | Contiene la finestra principale, i pannelli di ricerca, le finestre di dialogo e i grafici. `GraphGeneratorVisitor` usa il pattern Visitor per costruire le serie adatte a ciascun tipo di sensore. |

Il modello distingue i tipi di sensore e i relativi campioni attraverso le gerarchie `Sensor` e `DataPoint`. Nel file JSON l'array `users` raccoglie i profili, ciascuno con i suoi sensori e le relative misurazioni.
