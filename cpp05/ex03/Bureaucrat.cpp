#include "Bureaucrat.hpp"

const char *Bureaucrat::GradeTooHighException::what() const throw() {
	return ("Grade is to high! Max: 1");
}

const char *Bureaucrat::GradeTooLowException::what() const throw() {
	return ("Grade is to low! Min: 150");
}

Bureaucrat::Bureaucrat(std::string name, int grade) : _name(name), _grade(grade) {
	if (grade < 1)
		throw GradeTooHighException();
	if (grade > 150)
		throw GradeTooLowException();
}

Bureaucrat::Bureaucrat(const Bureaucrat &other) : _name(other._name) {
	*this = other;
}

Bureaucrat &Bureaucrat::operator=(const Bureaucrat &other) {
	if (this != &other)
		_grade = other._grade;
	return *this;
}

Bureaucrat::~Bureaucrat() {
}

std::string Bureaucrat::getName() const {
	return (_name);
}

int Bureaucrat::getGrade() const {
	return (_grade);
}

void Bureaucrat::incrementgrade() {
	if (_grade == 1)
		throw GradeTooHighException();
	_grade--;
}

void Bureaucrat::decrementgrade() {
	if (_grade == 150)
		throw GradeTooLowException();
	_grade++;
}

std::ostream &operator<<(std::ostream &out, const Bureaucrat &get) {
	out << get.getName() << ", bureaucrat grade " << get.getGrade();
	return (out);
}

void Bureaucrat::signForm(AForm &obj) {
	try
	{
		obj.beSigned(*this);
		std::cout << getName() << " signed " << obj.getName() << std::endl;
	}
	catch(const std::exception &e)
	{
		std::cout << getName() << " couldn't sign " << obj.getName() << " because " << e.what() << std::endl;
	}
}

void Bureaucrat::executeForm(AForm const &form) const {
	try {
		form.execute(*this);
		std::cout << getName() << " execute " << form.getName() << std::endl;
	}
	catch(const std::exception& e) {
		std::cout << getName() << " could not execute " << form.getName() << " because " << e.what() << std::endl;
	}
}