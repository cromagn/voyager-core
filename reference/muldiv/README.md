# HP-15C — reverse engineering della moltiplicazione e divisione
Prototipo compatibile con le primitive ALU di HP Core v0.4, senza fetch/decode ROM durante il calcolo C.

## Risultati
- Moltiplicazione reale: ingresso 0EE1, preparazione 0EE1–0EEE, ciclo 0EEF–0EF6, post-processing 0EF7–0F01 e normalizzazione 0F1B–0F1F.
- Divisione reale: ingresso 0F5F, preparazione 0F5F–0F78, ciclo 0F79–0F80, post-processing 0F81–0F84.
- Finalizzatore comune 0F02–0F15, incluso arrotondamento BCD e ricostruzione segno/esponente.
- Aritmetica su 14 cifre BCD. P=0 è la cifra meno significativa.
- Ingresso: A=Y e C=X nel formato HP (segno 0/9, mantissa 10 cifre, esponente 3 cifre in complemento a 10); decimal=true, P selezionato. B/M possono contenere scratch.
- Risultato: C. L'overflow/underflow del range utente e la gestione dello stack RPN, matrici, complessi e UI sono esterni. Non usare queste funzioni come API di calcolatrice completa.
- Divisione per zero: la ROM intercetta il caso nel dispatcher 0F4D–0F4E, ramo 0F65–0F66, 0FA8, 1385. Il C espone un proprio status in caso di ingresso con divisore zero.

## Algoritmo
Moltiplicazione: A accumulatore; B moltiplicando; C moltiplicatore; M conserva metadati segno ed esponente. P va da 0 a 12 con tre cifre iniziali nulle. A viene spostato a destra e B sommato tante volte quante indica la cifra corrente di C. Il contatore BCD di quella cifra viene distrutto (termina a 9 per effetto del prestito).
Divisione: A resto parziale, B divisore, C quoziente, P da 12 a 0. Sottrazioni successive fino a prestito, poi ripristino con una somma, shift a sinistra del resto. Il quoziente ha fino a 13 cifre prima della finalizzazione.
L'arrotondamento raddoppia il campo basso di tre cifre; se produce carry, incrementa il campo mantissa (half-up); il codice tratta l'eventuale riporto sulla mantissa.

## Validazione
Nonpareil: https://github.com/brouhaha/nonpareil
commit c347bc1ab20170c253512042f7aac0d952f304ea
ROM SHA256 dea4e861ad2aaa2bba49b5ea4e313a04f4fac9a4abf2516284ecc0f6f394568a
120 coppie di operandi: casi mirati (segni, zero, mantisse ampie, esponenti) e 100 generati con seed 15.
La CPU Nonpareil esegue realmente i tasti RPN, senza iniettare gli operandi. Lo stato C viene inizializzato dal punto di ingresso osservato. Per ogni istruzione nel core, confrontiamo PC logico, A/B/C/M/N, P/Q, decimal, carry prima dell'istruzione e lo stato di uscita.
120 moltiplicazioni (30504 stati) e 118 divisioni (34542 stati) tutte identiche. Due divisioni per zero solo ROM: Error 0 confermato, non equivalenza del dispatcher C. Nessuna divergenza nei percorsi eseguiti. Non è verifica esaustiva o su silicio fisico; il riferimento è l'emulatore.
La ROM e Nonpareil non sono inclusi. Il test richiede un checkout del repository, con le sorgenti e la ROM al percorso standard.
    make test NONPAREIL=/percorso/nonpareil
    make clean
Il C ha loop strutturati e chiamate all'ALU, non un interprete di opcode. L'observer è opzionale e usato per la verifica; può essere NULL.
