from astropy import units as u
from astropy.coordinates import SkyCoord, Galactic, EarthLocation, AltAz
import math


def main():
    #Vi behöver öppna både simbad-fil samt gaia-fil för att matcha de tillsammans för att kunna få temp
    with open("simbad.txt","r") as in_f,open("gaia.csv","r")as in_g,open("simbadname.txt")as in_name,open("simbadxyz.txt","w")as out_f:
        #Läs filer
        fullFile = in_f.read()
        fullGaia=in_g.read()
        fullNames=in_name.read()
        splitNames=fullNames.split("\n")
        splitGaia=fullGaia.split("\n")
        splitFile=fullFile.split("\n")
        #Simbadtest tar bara in 400
        #f=0
        #gaia- och simbad-filerna har blivit sorterade, när vi matchar två stjärnor så ökas index
        gaiaIdx=0
        for line in splitFile:
            data = line.split("|")
            #Initialisera alla variabler
            coordRAsc=0
            CoordDesc=0
            name=""
            magnitude=0
            luminosity=0
            baseLuminosity=3.0128*10**28
            solarLuminosity=3.83*10**26
            solarMass=1.9891*10**30
            spectralClass=""
            BP=0
            RP=0
            color=""
            temp=0
            #Simbadtest tar bara in 400
            #f+=1
            #if(f>=400):
             #   break
            #Checka att raden faktiskt har info (problem kommer med tomma rader)
            if(len(data)>2):
                #Definitioner
                name=data[0]
                spectralClass=data[7]
                spectralClass=spectralClass.strip(" ")
                data[5]=data[5].strip(" ")
                data[6]=data[6].strip(" ")
                coordRAsc=eval(data[3])
                CoordDesc=eval(data[4])
                #Vi går igenom gaia-filen för att matcha rätt stjärna i gaia med rätt stjärna i SIMBAD
                for i in splitGaia:
                    j=i.split(",")
                    data[1]=data[1].replace('"','')
                    #Vi går igenom simbadName filen för att matcha rätt stjärna med rätt namn


                    if(str(j[0])==data[1]):
                        gaiaIdx+=1
                        #Se till att Blue Photometry och Red Photometry faktiskt finns
                        if(j[1]!='' and j[2]!=''):
                            BP=float(j[1])
                            RP=float(j[2])
                        break
                for o in splitNames:
                    p=o.split("|")
                    if(o==""):
                        continue
                    if(str(p[2].strip("\""))==data[1]):
                        name=p[1]
                #Om varken BP/RP eller Spektralklass finns kan vi inte få temperatur, så stjärnan åker bort
                if(BP==0 and spectralClass==''):
                    continue
                #Magnitudberäkningar
                if(data[5]!=""):
                    magnitude=data[5]
                elif(data[6]!=""):
                    magnitude=float(data[6])+0.0176+0.00686*(BP-RP)+0.1732*(BP-RP)**2
                if(magnitude==""):
                    continue
                #Distans i ljusår
                d=1000*3.26156/float(data[2])
                absMagnitude=float(magnitude)-5*math.log(d/10)
                #Konstant som används för konvertering mellan magnitud och luminositet
                constant=-2.512
                luminosity=(10**(absMagnitude/constant))*baseLuminosity
                clrIndex=BP-RP
                #Använd Blue Photometry och Red Photometry för temperatur
                if(BP!='' and RP != ''):
                    temp=4600*(1/(0.92*clrIndex+1.7)+1/(0.92*clrIndex+0.62))
                #Använd första bokstaven i spektralklassen för att få ungefärlig temp, inte perfekt men är dock väldigt få stjärnor som lider av detta
                else:
                    base_temps = {
                        'O': 40000,
                        'B': 20000,
                        'A': 8500,
                        'F': 6500,
                        'G': 5800,
                        'K': 4500,
                        'M': 3200
                    }
                    temp = base_temps[spectralClass[0]]
                radius = math.sqrt(luminosity) * (5772/temp)**2
                diameter=radius*2
                mass=((luminosity/solarLuminosity*1.4)**(1/3.5))*solarMass
                #Ge stjärna en spektralklass, ger ingen siffra efteråt
                if(spectralClass==''):
                    if(temp>=30000):
                        spectralClass+="O"
                    elif(temp>=10000):
                        spectralClass+="B"
                    elif(temp>=7500):
                        spectralClass+="A"
                    elif(temp>=6000):
                        spectralClass+="F"
                    elif(temp>=5200):
                        spectralClass+="G"
                    elif(temp>=3700):
                        spectralClass+="K"
                    else:
                        spectralClass+="M"
                #Färg
                if(temp>=10000):
                    color="blue"
                elif(temp>=7500):
                    color="lightblue"
                elif(temp>=6000):
                    color="white"
                elif(temp>=5200):
                    color="yellow"
                elif(temp>=3700):
                    color="orange"
                else:
                    color="red"
                line=f"{name}|{diameter}|{color}|{coordRAsc}|{CoordDesc}|{spectralClass}|{d}|{mass}"
                #print(line)
                out_f.write(line+"\n")

main()
