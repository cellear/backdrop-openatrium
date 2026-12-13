@api
Feature: Documents (wiki pages)
  In order to keep shared documentation
  As a space member
  I need to write document pages and see their revisions

  Background:
    Given users:
      | name      | mail                  |
      | oa_writer | oa_writer@example.com |
    And spaces:
      | title     | visibility |
      | Docs Hub  | public     |
    And "oa_writer" is a member of the space "Docs Hub"

  Scenario: A member writes a document page
    Given I am logged in as "oa_writer"
    When I visit the node "Docs Hub"
    And I visit "node/add/oa-wiki-page"
    And I fill in "Title" with "Onboarding guide"
    And I fill in "Body" with "Step one: get a laptop."
    And I press "Publish"
    Then I should see "Document Page Onboarding guide has been created."
    And I should see "Step one: get a laptop."

  Scenario: Editing a document page keeps revisions
    Given I am logged in as "oa_writer"
    When I visit the node "Docs Hub"
    And I visit "node/add/oa-wiki-page"
    And I fill in "Title" with "Onboarding guide"
    And I fill in "Body" with "Step one: get a laptop."
    And I press "Publish"
    And I visit "edit" of the node "Onboarding guide"
    And I fill in "Body" with "Step one: get a laptop. Step two: get a badge."
    And I fill in "Revision log message" with "Added badge step"
    And I press "Save"
    Then I should see "Step two: get a badge."
    And the node "Onboarding guide" should have 2 revisions
