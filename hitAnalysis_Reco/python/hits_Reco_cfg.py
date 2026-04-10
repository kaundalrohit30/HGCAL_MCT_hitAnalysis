import FWCore.ParameterSet.Config as cms

process = cms.Process("HGC")

# Input file
process.source = cms.Source("PoolSource",
    fileNames = cms.untracked.vstring(
        'file:/eos/user/r/rkaundal/Rohit/HGCAL_git_nw/CMSSW_15_1_0_pre6/test/cass3.0/dataFiles/newGeom_1000Evts/step3DDDV19nO_zm2cosmic.root'
    )
)

process.TFileService = cms.Service(
    "TFileService",
    fileName = cms.string("output_MCT_hits_nwGeom_1000Evts.root")
)

process.maxEvents = cms.untracked.PSet(
    input = cms.untracked.int32(-1)
)


#process.load("testHGCalV19nO_zmReco_cff") #Geometry file for old geometry
process.load("testHGCalV19nO_zm2Reco_cff") #Geometry file for new geometry (1 more cassette added, layer 25 and 26)
process.load('Configuration.StandardSequences.Services_cff')

process.load('FWCore.MessageService.MessageLogger_cfi')
process.load("Configuration.StandardSequences.MagneticField_cff")
# Global tag
process.load("Configuration.StandardSequences.FrontierConditions_GlobalTag_cff")

from Configuration.AlCa.GlobalTag import GlobalTag
process.GlobalTag = GlobalTag(process.GlobalTag, 'auto:phase2_realistic_T33', '')

# Analyzer
process.hits = cms.EDAnalyzer("hitAnalysis_Reco",
    simHitsToken = cms.InputTag("HGCalRecHit","HGCEERecHits")
)

process.p = cms.Path(process.hits)
