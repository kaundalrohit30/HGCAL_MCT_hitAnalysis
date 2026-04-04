#Geometry files used in the config script (HGCAL_MCT_hitAnalysis/hitAnalysis_*/python directory) are taken from Vadim's area. 

In the python config file of both the analyzers (hitAnalysis_Reco, hitAnalysis_Sim):
change the input file i.e Step1*.root for SimHit analyzer and Step3*.root for RecHit analyzer

from HGCAL_MCT_hitAnalysis run: scram b -j8

from HGCAL_MCT_hitAnalysis/hitAnalysis_Sim/python run: cmsRun hits_Sim_cfg.py for simHits

from HGCAL_MCT_hitAnalysis/hitAnalysis_Reco/python run: cmsRun hits_Reco_cfg.py for RecHits

from HGCAL_MCT_hitAnalysis/hitAnalysis_Digi/python run: cmsRun hitDigi_cfg.py for Digis

it will generate a root file:> which have (x,y,z)--> hit info, detID, energy, digis