all: help

help:
	echo "custom bootstrap"

build:
	#sass scss/custom.scss >stijl.css
	sass --error-css --verbose scss/custom.scss stijl.css

install:
	cp -v stijl.css ../assets/styles/
	cp -v stijl.css.map ../assets/styles/
