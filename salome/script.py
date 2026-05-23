#!/usr/bin/env python

###
### This file is generated automatically by SALOME v9.15.0 with dump python functionality
###

import sys
import salome
import json
import os

salome.salome_init()
import salome_notebook
notebook = salome_notebook.NoteBook()

###
### SHAPER component
###

from SketchAPI import *

from salome.shaper import model

model.begin()
partSet = model.moduleDocument()

### Create Part
Part_1 = model.addPart(partSet)
Part_1_doc = Part_1.document()

model.do()

### Get params
script_dir = os.path.dirname(os.path.abspath(__file__))
settings_path = script_dir.rsplit('/', 1)[0] + '/settings.json'
try:
    with open(settings_path, 'r') as file:
        data = json.load(file)
        geom_params = data["geom_params"]
        D_param = geom_params["D"]
        M_param = geom_params["M"]
        dd_param = geom_params["d"]
        L_param = geom_params["L"]
        ll_param = geom_params["l"]
        W_param = geom_params["W"]
        A_param = geom_params["A"]
        segments = int(geom_params["segments"])
    pass
except Exception as e:
  print(e)
  sys.exit(1)

segments_num_main = segments
segments_num_sub = segments_num_main // 3
segments_num_single = 1

### Create Part
Part_2 = model.addPart(partSet)
Part_2_doc = Part_2.document()
model.addParameter(Part_2_doc, "D", 'D_param')
model.addParameter(Part_2_doc, "M", 'M_param')
model.addParameter(Part_2_doc, "dd", 'dd_param')
model.addParameter(Part_2_doc, "L", 'L_param')
model.addParameter(Part_2_doc, "ll", 'll_param')
model.addParameter(Part_2_doc, "W", 'W_param')
model.addParameter(Part_2_doc, "A", 'A_param')

### Create Sketch
Sketch_1 = model.addSketch(Part_2_doc, model.defaultPlane("XOY"))

### Create SketchLine
SketchLine_1 = Sketch_1.addLine(0, 0, 350, 0)

### Create SketchProjection
SketchProjection_1 = Sketch_1.addProjection(model.selection("VERTEX", "PartSet/Origin"), False)
SketchPoint_1 = SketchProjection_1.createdFeature()
Sketch_1.setCoincident(SketchLine_1.startPoint(), SketchPoint_1.result(), True)
Sketch_1.setHorizontal(SketchLine_1.result(), True)

### Create SketchLine
SketchLine_2 = Sketch_1.addLine(350, 0, 350, 150)
Sketch_1.setCoincident(SketchLine_1.endPoint(), SketchLine_2.startPoint(), True)
Sketch_1.setVertical(SketchLine_2.result(), True)

### Create SketchLine
SketchLine_3 = Sketch_1.addLine(350, 150, 298.2050807555042, 150)
Sketch_1.setCoincident(SketchLine_2.endPoint(), SketchLine_3.startPoint(), True)

### Create SketchLine
SketchLine_4 = Sketch_1.addLine(298.2050807555042, 150, 125, 50)
Sketch_1.setCoincident(SketchLine_3.endPoint(), SketchLine_4.startPoint(), True)

### Create SketchLine
SketchLine_5 = Sketch_1.addLine(125, 50, 100, 50)
Sketch_1.setCoincident(SketchLine_4.endPoint(), SketchLine_5.startPoint(), True)
Sketch_1.setHorizontal(SketchLine_5.result(), True)

### Create SketchLine
SketchLine_6 = Sketch_1.addLine(100, 50, 100, 75)
Sketch_1.setCoincident(SketchLine_5.endPoint(), SketchLine_6.startPoint(), True)
Sketch_1.setVertical(SketchLine_6.result(), True)

### Create SketchLine
SketchLine_7 = Sketch_1.addLine(100, 75, 195.2627944155273, 130)
Sketch_1.setCoincident(SketchLine_6.endPoint(), SketchLine_7.startPoint(), True)

### Create SketchLine
SketchLine_8 = Sketch_1.addLine(195.2627944155273, 130, 195.2627944155273, 150)
Sketch_1.setCoincident(SketchLine_7.endPoint(), SketchLine_8.startPoint(), True)
Sketch_1.setVertical(SketchLine_8.result(), True)

### Create SketchLine
SketchLine_9 = Sketch_1.addLine(195.2627944155273, 150, 0, 150)
Sketch_1.setCoincident(SketchLine_8.endPoint(), SketchLine_9.startPoint(), True)
Sketch_1.setHorizontal(SketchLine_9.result(), True)

### Create SketchLine
SketchLine_10 = Sketch_1.addLine(0, 150, 0, 0)
Sketch_1.setCoincident(SketchLine_9.endPoint(), SketchLine_10.startPoint(), True)
Sketch_1.setCoincident(SketchLine_1.startPoint(), SketchLine_10.endPoint(), True)
Sketch_1.setVertical(SketchLine_10.result(), True)
Sketch_1.setParallel(SketchLine_4.result(), SketchLine_7.result(), True)
Sketch_1.setEqual(SketchLine_5.result(), SketchLine_6.result(), True)
Sketch_1.setCollinear(SketchLine_9.result(), SketchLine_3.result(), True)
Sketch_1.setHorizontalDistance(SketchAPI_Point(SketchPoint_1).coordinates(), SketchLine_1.endPoint(), "L", True)
Sketch_1.setHorizontalDistance(SketchLine_6.endPoint(), SketchAPI_Point(SketchPoint_1).coordinates(), "ll", True)
Sketch_1.setVerticalDistance(SketchAPI_Point(SketchPoint_1).coordinates(), SketchLine_10.startPoint(), "D/2", True)
Sketch_1.setVerticalDistance(SketchLine_6.startPoint(), SketchAPI_Point(SketchPoint_1).coordinates(), "dd/2", True)
Sketch_1.setVerticalDistance(SketchLine_6.endPoint(), SketchAPI_Point(SketchPoint_1).coordinates(), "M/2", True)
Sketch_1.setVerticalDistance(SketchLine_9.startPoint(), SketchLine_7.endPoint(), "W", True)

### Create SketchConstraintAngle
Sketch_1.setAngle(SketchLine_4.result(), SketchLine_1.result(), "A", type = "Direct", is_active = True)

### Create SketchLine
SketchLine_11 = Sketch_1.addLine(100, 75, 100, 150)
Sketch_1.setCoincident(SketchLine_6.endPoint(), SketchLine_11.startPoint(), True)
Sketch_1.setCoincident(SketchLine_11.endPoint(), SketchLine_9.result(), True)
Sketch_1.setVertical(SketchLine_11.result(), True)

### Create SketchLine
SketchLine_12 = Sketch_1.addLine(100, 50, 100, 0)
Sketch_1.setCoincident(SketchLine_5.endPoint(), SketchLine_12.startPoint(), True)
Sketch_1.setCoincident(SketchLine_12.endPoint(), SketchLine_1.result(), True)
Sketch_1.setVertical(SketchLine_12.result(), True)

### Create SketchLine
SketchLine_13 = Sketch_1.addLine(125, 50, 125, 0)
Sketch_1.setCoincident(SketchLine_4.endPoint(), SketchLine_13.startPoint(), True)
Sketch_1.setCoincident(SketchLine_13.endPoint(), SketchLine_1.result(), True)
Sketch_1.setVertical(SketchLine_13.result(), True)

### Create SketchLine
SketchLine_14 = Sketch_1.addLine(298.2050807555042, 150, 298.2050807568878, 0)
Sketch_1.setCoincident(SketchLine_3.endPoint(), SketchLine_14.startPoint(), True)
Sketch_1.setCoincident(SketchLine_14.endPoint(), SketchLine_1.result(), True)
Sketch_1.setVertical(SketchLine_14.result(), True)

### Create SketchLine
SketchLine_15 = Sketch_1.addLine(100, 50, 0, 50)
Sketch_1.setCoincident(SketchLine_5.endPoint(), SketchLine_15.startPoint(), True)
Sketch_1.setCoincident(SketchLine_15.endPoint(), SketchLine_10.result(), True)
Sketch_1.setHorizontal(SketchLine_15.result(), True)

### Create SketchLine
SketchLine_16 = Sketch_1.addLine(100, 75, 0, 75)
Sketch_1.setCoincident(SketchLine_6.endPoint(), SketchLine_16.startPoint(), True)
Sketch_1.setCoincident(SketchLine_16.endPoint(), SketchLine_10.result(), True)
Sketch_1.setHorizontal(SketchLine_16.result(), True)
model.do()

### Create Face
Face_1_objects = [model.selection("FACE", "Sketch_1/Face-SketchLine_1r-SketchLine_12r-SketchLine_15f-SketchLine_10f"),
                  model.selection("FACE", "Sketch_1/Face-SketchLine_6f-SketchLine_16f-SketchLine_10f-SketchLine_15r"),
                  model.selection("FACE", "Sketch_1/Face-SketchLine_9f-SketchLine_10f-SketchLine_16r-SketchLine_11f"),
                  model.selection("FACE", "Sketch_1/Face-SketchLine_7f-SketchLine_8f-SketchLine_9f-SketchLine_11r"),
                  model.selection("FACE", "Sketch_1/Face-SketchLine_1r-SketchLine_13r-SketchLine_5f-SketchLine_12f"),
                  model.selection("FACE", "Sketch_1/Face-SketchLine_1r-SketchLine_14r-SketchLine_4f-SketchLine_13f"),
                  model.selection("FACE", "Sketch_1/Face-SketchLine_1r-SketchLine_2f-SketchLine_3f-SketchLine_14f")]
Face_1 = model.addFace(Part_2_doc, Face_1_objects)

### Create Shell
Shell_1_objects = [model.selection("FACE", "Sketch_1/Face-SketchLine_1r-SketchLine_12r-SketchLine_15f-SketchLine_10f"),
                   model.selection("FACE", "Sketch_1/Face-SketchLine_6f-SketchLine_16f-SketchLine_10f-SketchLine_15r"),
                   model.selection("FACE", "Sketch_1/Face-SketchLine_9f-SketchLine_10f-SketchLine_16r-SketchLine_11f"),
                   model.selection("FACE", "Sketch_1/Face-SketchLine_7f-SketchLine_8f-SketchLine_9f-SketchLine_11r"),
                   model.selection("FACE", "Sketch_1/Face-SketchLine_1r-SketchLine_13r-SketchLine_5f-SketchLine_12f"),
                   model.selection("FACE", "Sketch_1/Face-SketchLine_1r-SketchLine_14r-SketchLine_4f-SketchLine_13f"),
                   model.selection("FACE", "Sketch_1/Face-SketchLine_1r-SketchLine_2f-SketchLine_3f-SketchLine_14f")]
Shell_1 = model.addShell(Part_2_doc, Shell_1_objects)

### Create Revolution
Revolution_1 = model.addRevolution(Part_2_doc, [model.selection("SHELL", "Shell_1_1")], model.selection("EDGE", "PartSet/OX"), 2.5, 2.5, "Faces")

### Create Group
Group_1_objects = [model.selection("EDGE", "[Revolution_1_1_2/Generated_Face&Sketch_1/SketchLine_10][Revolution_1_1_2/Generated_Face&Sketch_1/SketchLine_15]"),
                   model.selection("EDGE", "[Revolution_1_1_2/Generated_Face&Sketch_1/SketchLine_16][Revolution_1_1_2/Generated_Face&Sketch_1/SketchLine_10]"),
                   model.selection("EDGE", "[Revolution_1_1_3/Generated_Face&Sketch_1/SketchLine_9][Revolution_1_1_3/Generated_Face&Sketch_1/SketchLine_10]"),
                   model.selection("EDGE", "[Revolution_1_1_3/Generated_Face&Sketch_1/SketchLine_9][Revolution_1_1_3/Generated_Face&Sketch_1/SketchLine_11]"),
                   model.selection("EDGE", "[Revolution_1_1_4/Generated_Face&Sketch_1/SketchLine_8][Revolution_1_1_4/Generated_Face&Sketch_1/SketchLine_9]"),
                   model.selection("EDGE", "[Revolution_1_1_4/Generated_Face&Sketch_1/SketchLine_7][Revolution_1_1_4/Generated_Face&Sketch_1/SketchLine_8]"),
                   model.selection("EDGE", "[Revolution_1_1_2/Generated_Face&Sketch_1/SketchLine_6][Revolution_1_1_2/Generated_Face&Sketch_1/SketchLine_16]"),
                   model.selection("EDGE", "[Revolution_1_1_1/Generated_Face&Sketch_1/SketchLine_12][Revolution_1_1_1/Generated_Face&Sketch_1/SketchLine_15]"),
                   model.selection("EDGE", "[Revolution_1_1_5/Generated_Face&Sketch_1/SketchLine_13][Revolution_1_1_5/Generated_Face&Sketch_1/SketchLine_5]"),
                   model.selection("EDGE", "[Revolution_1_1_6/Generated_Face&Sketch_1/SketchLine_14][Revolution_1_1_6/Generated_Face&Sketch_1/SketchLine_4]"),
                   model.selection("EDGE", "[Revolution_1_1_7/Generated_Face&Sketch_1/SketchLine_2][Revolution_1_1_7/Generated_Face&Sketch_1/SketchLine_3]")]
Group_1 = model.addGroup(Part_2_doc, "Edges", Group_1_objects)

### Create Group
Group_2 = model.addGroup(Part_2_doc, "Faces", [model.selection("FACE", "Revolution_1_1_1/Generated_Face&Sketch_1/SketchLine_10"), model.selection("FACE", "Revolution_1_1_1/Generated_Face&Sketch_1/SketchLine_12")])

### Create Group
Group_3_objects = [model.selection("EDGE", "[Revolution_1_1_2/Generated_Face&Sketch_1/SketchLine_15][Revolution_1_1_2/To_Face]"),
                   model.selection("EDGE", "[Revolution_1_1_2/Generated_Face&Sketch_1/SketchLine_16][Revolution_1_1_2/To_Face]"),
                   model.selection("EDGE", "[Revolution_1_1_3/Generated_Face&Sketch_1/SketchLine_9][Revolution_1_1_3/To_Face]"),
                   model.selection("EDGE", "[Revolution_1_1_3/Generated_Face&Sketch_1/SketchLine_9][Revolution_1_1_3/From_Face]"),
                   model.selection("EDGE", "[Revolution_1_1_2/Generated_Face&Sketch_1/SketchLine_16][Revolution_1_1_2/From_Face]"),
                   model.selection("EDGE", "[Revolution_1_1_2/Generated_Face&Sketch_1/SketchLine_15][Revolution_1_1_2/From_Face]"),
                   model.selection("EDGE", "[Revolution_1_1_1/From_Face][Revolution_1_1_1/To_Face]")]
Group_3 = model.addGroup(Part_2_doc, "Edges", Group_3_objects)

### Create Group
Group_4_objects = [model.selection("FACE", "Revolution_1_1_1/To_Face"),
                   model.selection("FACE", "Revolution_1_1_2/To_Face"),
                   model.selection("FACE", "Revolution_1_1_3/To_Face"),
                   model.selection("FACE", "Revolution_1_1_4/To_Face"),
                   model.selection("FACE", "Revolution_1_1_5/To_Face"),
                   model.selection("FACE", "Revolution_1_1_6/To_Face"),
                   model.selection("FACE", "Revolution_1_1_7/To_Face")]
Group_4 = model.addGroup(Part_2_doc, "Faces", Group_4_objects)
Group_4.setName("front")
Group_4.result().setName("front")

### Create Group
Group_5_objects = [model.selection("FACE", "Revolution_1_1_1/From_Face"),
                   model.selection("FACE", "Revolution_1_1_2/From_Face"),
                   model.selection("FACE", "Revolution_1_1_3/From_Face"),
                   model.selection("FACE", "Revolution_1_1_4/From_Face"),
                   model.selection("FACE", "Revolution_1_1_5/From_Face"),
                   model.selection("FACE", "Revolution_1_1_6/From_Face"),
                   model.selection("FACE", "Revolution_1_1_7/From_Face")]
Group_5 = model.addGroup(Part_2_doc, "Faces", Group_5_objects)
Group_5.setName("back")
Group_5.result().setName("back")

### Create Group
Group_6_objects = [model.selection("FACE", "Revolution_1_1_3/Generated_Face&Sketch_1/SketchLine_9"),
                   model.selection("FACE", "Revolution_1_1_4/Generated_Face&Sketch_1/SketchLine_9"),
                   model.selection("FACE", "Revolution_1_1_4/Generated_Face&Sketch_1/SketchLine_8"),
                   model.selection("FACE", "Revolution_1_1_4/Generated_Face&Sketch_1/SketchLine_7"),
                   model.selection("FACE", "Revolution_1_1_2/Generated_Face&Sketch_1/SketchLine_6"),
                   model.selection("FACE", "Revolution_1_1_5/Generated_Face&Sketch_1/SketchLine_5"),
                   model.selection("FACE", "Revolution_1_1_6/Generated_Face&Sketch_1/SketchLine_4"),
                   model.selection("FACE", "Revolution_1_1_7/Generated_Face&Sketch_1/SketchLine_3")]
Group_6 = model.addGroup(Part_2_doc, "Faces", Group_6_objects)
Group_6.setName("wall")
Group_6.result().setName("wall")

### Create Group
Group_7_objects = [model.selection("FACE", "Revolution_1_1_1/Generated_Face&Sketch_1/SketchLine_10"),
                   model.selection("FACE", "Revolution_1_1_2/Generated_Face&Sketch_1/SketchLine_10"),
                   model.selection("FACE", "Revolution_1_1_3/Generated_Face&Sketch_1/SketchLine_10")]
Group_7 = model.addGroup(Part_2_doc, "Faces", Group_7_objects)
Group_7.setName("inlet")
Group_7.result().setName("inlet")

### Create Group
Group_8 = model.addGroup(Part_2_doc, "Faces", [model.selection("FACE", "Revolution_1_1_7/Generated_Face&Sketch_1/SketchLine_2")])
Group_8.setName("outlet")
Group_8.result().setName("outlet")

### Create Group
Group_9_objects = [model.selection("EDGE", "[Revolution_1_1_5/Generated_Face&Sketch_1/SketchLine_5][Revolution_1_1_5/From_Face]"),
                   model.selection("EDGE", "[Revolution_1_1_5/Generated_Face&Sketch_1/SketchLine_5][Revolution_1_1_5/To_Face]"),
                   model.selection("EDGE", "[Revolution_1_1_5/From_Face][Revolution_1_1_5/To_Face]")]
Group_9 = model.addGroup(Part_2_doc, "Edges", Group_9_objects)

### Create Group
Group_10_objects = [model.selection("EDGE", "[Revolution_1_1_2/Generated_Face&Sketch_1/SketchLine_10][Revolution_1_1_2/To_Face]"),
                    model.selection("EDGE", "[Revolution_1_1_2/Generated_Face&Sketch_1/SketchLine_10][Revolution_1_1_2/From_Face]"),
                    model.selection("EDGE", "[Revolution_1_1_2/Generated_Face&Sketch_1/SketchLine_6][Revolution_1_1_2/To_Face]"),
                    model.selection("EDGE", "[Revolution_1_1_2/Generated_Face&Sketch_1/SketchLine_6][Revolution_1_1_2/From_Face]")]
Group_10 = model.addGroup(Part_2_doc, "Edges", Group_10_objects)

### Create Group
Group_11_objects = [model.selection("EDGE", "[Revolution_1_1_7/Generated_Face&Sketch_1/SketchLine_3][Revolution_1_1_7/To_Face]"),
                    model.selection("EDGE", "[Revolution_1_1_7/Generated_Face&Sketch_1/SketchLine_3][Revolution_1_1_7/From_Face]"),
                    model.selection("EDGE", "[Revolution_1_1_7/From_Face][Revolution_1_1_7/To_Face]")]
Group_11 = model.addGroup(Part_2_doc, "Edges", Group_11_objects)

model.end()

###
### SHAPERSTUDY component
###

model.publishToShaperStudy()
import SHAPERSTUDY
Face_1_1, = SHAPERSTUDY.shape(model.featureStringId(Face_1))
Face_1_2, = SHAPERSTUDY.shape(model.featureStringId(Face_1, 1))
Face_1_3, = SHAPERSTUDY.shape(model.featureStringId(Face_1, 2))
Face_1_4, = SHAPERSTUDY.shape(model.featureStringId(Face_1, 3))
Face_1_5, = SHAPERSTUDY.shape(model.featureStringId(Face_1, 4))
Face_1_6, = SHAPERSTUDY.shape(model.featureStringId(Face_1, 5))
Face_1_7, = SHAPERSTUDY.shape(model.featureStringId(Face_1, 6))
Revolution_1_1, Group_1_1, Group_2_1, Group_3_1, front, back, wall, inlet, outlet, Group_9_1, Group_10_1, Group_11_1, = SHAPERSTUDY.shape(model.featureStringId(Revolution_1))
###
### SMESH component
###

import  SMESH, SALOMEDS
from salome.smesh import smeshBuilder

smesh = smeshBuilder.New()
#smesh.SetEnablePublish( False ) # Set to False to avoid publish in study if not needed or in some particular situations:
                                 # multiples meshes built in parallel, complex and numerous mesh edition (performance)

Mesh_1 = smesh.Mesh(Revolution_1_1,'Mesh_1')
Regular_1D = Mesh_1.Segment()
Number_of_Segments_15 = Regular_1D.NumberOfSegments(segments_num_main,None,[])
Prism_3D = Mesh_1.Prism()
front_1 = Mesh_1.GroupOnGeom(front,'front',SMESH.FACE)
back_1 = Mesh_1.GroupOnGeom(back,'back',SMESH.FACE)
wall_1 = Mesh_1.GroupOnGeom(wall,'wall',SMESH.FACE)
inlet_1 = Mesh_1.GroupOnGeom(inlet,'inlet',SMESH.FACE)
outlet_1 = Mesh_1.GroupOnGeom(outlet,'outlet',SMESH.FACE)
Regular_1D_1 = Mesh_1.Segment(geom=Group_1_1)
Sub_mesh_1 = Regular_1D_1.GetSubMesh()
Number_of_Segments_1 = Regular_1D_1.NumberOfSegments(segments_num_single,None,[])
Regular_1D_2 = Mesh_1.Segment(geom=Group_2_1)
smeshObj_1 = Regular_1D_2.GetSubMesh()
status = Mesh_1.AddHypothesis(Number_of_Segments_15,Group_2_1)
Quadrangle_2D = Mesh_1.Quadrangle(algo=smeshBuilder.QUADRANGLE,geom=Group_2_1)
isDone = Mesh_1.SetMeshOrder( [ [ Sub_mesh_1, smeshObj_1 ] ])
[ front_1, back_1, wall_1, inlet_1, outlet_1 ] = Mesh_1.GetGroups()
Mesh_1.GetMesh().RemoveSubMesh( smeshObj_1 )
Regular_1D_3 = Mesh_1.Segment(geom=Group_2_1)
status = Mesh_1.AddHypothesis(Number_of_Segments_15,Group_2_1)
RadialQuadrangle_1D2D = Mesh_1.Quadrangle(algo=smeshBuilder.RADIAL_QUAD,geom=Group_2_1)
[ front_1, back_1, wall_1, inlet_1, outlet_1 ] = Mesh_1.GetGroups()
Regular_1D_4 = Mesh_1.Segment(geom=Group_9_1)
Number_of_Segments_5 = Regular_1D_4.NumberOfSegments(segments_num_sub)
[ front_1, back_1, wall_1, inlet_1, outlet_1 ] = Mesh_1.GetGroups()
Regular_1D_5 = Mesh_1.Segment(geom=Group_10_1)
status = Mesh_1.AddHypothesis(Number_of_Segments_5,Group_10_1)
[ front_1, back_1, wall_1, inlet_1, outlet_1 ] = Mesh_1.GetGroups()
Regular_1D_6 = Mesh_1.Segment(geom=Group_11_1)
status = Mesh_1.AddHypothesis(Number_of_Segments_5,Group_11_1)
isDone = Mesh_1.Compute()
Mesh_1.CheckCompute()
[ front_1, back_1, wall_1, inlet_1, outlet_1 ] = Mesh_1.GetGroups()
Sub_mesh_2 = Mesh_1.GetSubMesh( Group_2_1, 'Sub-mesh_2' )
Sub_mesh_3 = Regular_1D_4.GetSubMesh()
Sub_mesh_4 = Regular_1D_5.GetSubMesh()
Sub_mesh_5 = Regular_1D_6.GetSubMesh()

## some objects were removed
aStudyBuilder = salome.myStudy.NewBuilder()
SO = salome.myStudy.FindObjectIOR(salome.myStudy.ConvertObjectToIOR(smeshObj_1))
if SO: aStudyBuilder.RemoveObjectWithChildren(SO)

## Set names of Mesh objects
smesh.SetName(front_1, 'front')
smesh.SetName(Sub_mesh_1, 'Sub-mesh_1')
smesh.SetName(RadialQuadrangle_1D2D.GetAlgorithm(), 'RadialQuadrangle_1D2D')
smesh.SetName(Sub_mesh_4, 'Sub-mesh_4')
smesh.SetName(Sub_mesh_2, 'Sub-mesh_2')
smesh.SetName(Sub_mesh_3, 'Sub-mesh_3')
smesh.SetName(Number_of_Segments_5, 'Number of Segments_5')
smesh.SetName(Mesh_1.GetMesh(), 'Mesh_1')
smesh.SetName(Number_of_Segments_15, 'Number of Segments_15')
smesh.SetName(inlet_1, 'inlet')
smesh.SetName(Sub_mesh_5, 'Sub-mesh_5')
smesh.SetName(outlet_1, 'outlet')
smesh.SetName(back_1, 'back')
smesh.SetName(Quadrangle_2D.GetAlgorithm(), 'Quadrangle_2D')
smesh.SetName(Regular_1D.GetAlgorithm(), 'Regular_1D')
smesh.SetName(wall_1, 'wall')
smesh.SetName(Number_of_Segments_1, 'Number of Segments_1')
smesh.SetName(Prism_3D.GetAlgorithm(), 'Prism_3D')

try:
  Mesh_1.ExportUNV("/home/matvey/repos/QtCFDProj/salome/Mesh.unv")
  pass
except Exception as e:
  print(e)


if salome.sg.hasDesktop():
  salome.sg.updateObjBrowser()
