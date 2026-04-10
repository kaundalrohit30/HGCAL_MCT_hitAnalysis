import FWCore.ParameterSet.Config as cms

#from Configuration.Eras.Era_Phase2C26I13M9_cff import Phase2C26I13M9
#from Configuration.Eras.Modifier_phase2_hgcalOnly_cff import phase2_hgcalOnly
#from Configuration.Eras.Modifier_phase2_hgcalV19_cff import phase2_hgcalV19

#import Configuration.Geometry.defaultPhase2ConditionsEra_cff as _settings
#GLOBAL_TAG, ERA = _settings.get_era_and_conditions("Run4D122")

process = cms.Process("HGC")

#parse command line arguments (this part we are not using)
from FWCore.ParameterSet.VarParsing import VarParsing
options = VarParsing ('standard')
options.register('input', 
                 '/eos/cms/store/group/dpg_hgcal/comm_hgcal/Production/TTbar_TuneCP5_14TeV-pythia8_PU200_aged_CMSSW_14_1_0_pre1_Extended2026D99',
                 VarParsing.multiplicity.singleton, 
                 VarParsing.varType.string, 
                 "input directory")
options.register('adcThrMIP',
                 0.5, 
                 VarParsing.multiplicity.singleton, 
                 VarParsing.varType.float, 
                 "threshold (in-time)")
options.register('scaleByDoseFactor',
                 1.0, 
                 VarParsing.multiplicity.singleton, 
                 VarParsing.varType.float, 
                 "scale fluence by this factor")
options.register('adcThrMIPbxm1',
                 2.5, 
                 VarParsing.multiplicity.singleton, 
                 VarParsing.varType.float, 
                 "threshold (BX-1)")
options.register('fold',
                 False,
                 VarParsing.multiplicity.singleton,
                 VarParsing.varType.bool,
                 "fold wafers histos x6/x3 for EE/HE")
options.register('geometry', 
                 'Extended2026D99', 
                 VarParsing.multiplicity.singleton, 
                 VarParsing.varType.string, 
                 'geometry to use')
options.parseArguments()

# Input file
process.source = cms.Source("PoolSource",
    fileNames = cms.untracked.vstring(
        'file:/eos/user/r/rkaundal/Rohit/HGCAL_git_nw/CMSSW_15_1_0_pre6/test/cass3.0/dataFiles/newGeom_1000Evts/step2DDDV19nO_zm2cosmic.root'
    )
)

process.TFileService = cms.Service(
    "TFileService",
    fileName = cms.string("HGCalDigi_1000_Evts_nwGeom_waferHistos.root")
)

process.maxEvents = cms.untracked.PSet(
    input = cms.untracked.int32(-1)
)

process.load("FWCore.MessageLogger.MessageLogger_cfi")
process.MessageLogger.cerr.FwkReport.reportEvery = 100

process.load("testHGCalV19nO_zmReco_cff") #old full geom

#process.load("testHGCalV19nO_zm2Reco_cff") #Geometry file for new geometry (1 cassette added, layer 25 and 26)
process.load('Configuration.StandardSequences.Services_cff')

process.load('FWCore.MessageService.MessageLogger_cfi')
#process.load("Configuration.Geometry.GeometryExtendedRun4D122Reco_cff")
process.load("Configuration.StandardSequences.MagneticField_cff")
#process.load("Configuration.StandardSequences.GeometryRecoDB_cff")
#process.es_prefer_ZdcGeometryFromDBEP = cms.ESPrefer("ZdcGeometryFromDBEP")

#process.load("Geometry.HGCalGeometry.HGCalGeometryESProducer_cfi")
#process.load("Geometry.CaloEventSetup.CaloGeometryBuilder_cfi")
#process.load("Geometry.CaloEventSetup.CaloGeometry_cff")

#process.load("Geometry.HGCalCommonData.testHGCalV19nXML_cfi")
#process.load("Geometry.CaloEventSetup.HGCalTopology_cfi")
# Global tag
process.load("Configuration.StandardSequences.FrontierConditions_GlobalTag_cff")

from Configuration.AlCa.GlobalTag import GlobalTag
process.GlobalTag = GlobalTag(process.GlobalTag, 'auto:phase2_realistic_T33', '')

from SimCalorimetry.HGCalSimProducers.hgcalDigitizer_cfi import HGCAL_ileakParam_toUse,HGCAL_cceParams_toUse

# Analyzer
process.hits = cms.EDAnalyzer("hitAnalysis_Digi_test",
    digiHitsToken = cms.InputTag("simHGCalUnsuppressedDigis","EE"),
    adcThrMIP = cms.double(options.adcThrMIP),
    adcThrMIPbxm1 = cms.double(options.adcThrMIPbxm1),
    doseMap = cms.string('SimCalorimetry/HGCalSimProducers/data/doseParams_3000fb_fluka-3.7.20.txt'),
    scaleByDoseAlgo = cms.uint32(0),
    scaleByDoseFactor = cms.double(options.scaleByDoseFactor),
    ileakParam = HGCAL_ileakParam_toUse,
    cceParams = HGCAL_cceParams_toUse
)

process.p = cms.Path(process.hits)
