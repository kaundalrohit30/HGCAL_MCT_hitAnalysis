In the python config file of both the analyzers (hitAnalysis_Reco, hitAnalysis_Sim):
change the input file i.e Step1*.root for SimHit analyzer and Step3*.root for RecHit analyzer

from MCT_HitAnalysis run: scram b -j8

from MCT_HitAnalysis/hitAnalysis_Sim/python run: cmsRun hits_Sim_cfg.py for simHits

from MCT_HitAnalysis/hitAnalysis_Reco/python run: cmsRun hits_Reco_cfg.py for RecHits

it will generate a root file:> which have (x,y,z)--> hit info, detID, energy