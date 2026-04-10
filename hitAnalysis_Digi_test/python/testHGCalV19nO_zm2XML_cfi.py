import FWCore.ParameterSet.Config as cms

# This config was generated automatically using generate2026Geometry.py
# If you notice a mistake, please update the generating script, not just this config

XMLIdealGeometryESSource = cms.ESSource("XMLIdealGeometryESSource",
    geomXMLFiles = cms.vstring(
        'Geometry/CMSCommonData/data/materials/2030/v1/materials.xml',
        'Geometry/CMSCommonData/data/rotations.xml',
#        'Geometry/CMSCommonData/data/extend/v2/cmsextent.xml',
        'Geometry/HGCalCommonData/data/hgcCassette/v03/cmsextent.xml',
        'Geometry/CMSCommonData/data/cavernData/2021/v1/cavernData.xml',
#        'Geometry/CMSCommonData/data/cms/2030/v5/cms.xml',
        'Geometry/HGCalCommonData/data/hgcCassette/v03/cms.xml',
        'Geometry/CMSCommonData/data/cmsMother.xml',
        'Geometry/CMSCommonData/data/eta3/etaMax.xml',
#        'Geometry/CMSCommonData/data/caloBase/2030/v7/caloBase.xml',
        'Geometry/HGCalCommonData/data/hgcCassette/v03/caloBase.zm.xml',
        'Geometry/CMSCommonData/data/cmsCalo.xml',
        'Geometry/HGCalCommonData/data/hgcalMaterial/v3/hgcalMaterial.xml',
#        'Geometry/HGCalCommonData/data/hgcal/v19/hgcal.xml',
        'Geometry/HGCalCommonData/data/hgcCassette/v03/hgcal.zm.xml',
#        'Geometry/HGCalCommonData/data/hgcalcell/v19/hgcalcell.xml',        
        'Geometry/HGCalCommonData/data/hgcalwafer/v19n/hgcalwafer.xml',
#        'Geometry/HGCalCommonData/data/hgcalPassive/v19/hgcalPassive.xml',
        'Geometry/HGCalCommonData/data/hgcCassette/v03/hgcalPassive.xml',
        'Geometry/HGCalCommonData/data/hgcCassette/v03/hgcalEE.2.xml',
        'Geometry/HGCalCommonData/data/hgcCassette/v03/hgcalCons.v19n.2.xml',
        'Geometry/HGCalCommonData/data/hgcCassette/v03/hgcalConsData.2.xml',
#        'Geometry/HGCalSimData/data/hgcsensv15.xml',
        'Geometry/HGCalCommonData/data/hgcCassette/v03/hgcsensv19n.xml',
        'Geometry/HcalSimData/data/CaloUtil/2030/v2c/CaloUtil.xml',
#        'Geometry/HGCalSimData/data/hgcProdCutsv15.xml',
        'Geometry/HGCalCommonData/data/hgcCassette/v03/hgcProdCutsv15.xml',
#        'Geometry/CMSCommonData/data/FieldParameters.xml',
    ),
    rootNodeName = cms.string('cms:OCMS')
)
